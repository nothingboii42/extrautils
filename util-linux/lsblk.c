#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#define SYS_BLOCK "/sys/class/block"
#define MAX_MOUNTS 512

// structure to map a device path to its mount point
typedef struct {
    char device[256];
    char mount_point[512];
} MountInfo;

MountInfo mount_list[MAX_MOUNTS];
int mount_count = 0;

// parse /proc/mounts to populate our mount map
void load_mount_points() {
    FILE *fp = fopen("/proc/mounts", "r");
    if (!fp) return;

    char dev[256], mnt[512], type[64], opts[512];
    int dummy1, dummy2;

    while (fscanf(fp, "%255s %511s %63s %511s %d %d", dev, mnt, type, opts, &dummy1, &dummy2) == 6) {
        if (mount_count >= MAX_MOUNTS) break;

        // store the absolute device string
        strncpy(mount_list[mount_count].device, dev, sizeof(mount_list[mount_count].device) - 1);
        strncpy(mount_list[mount_count].mount_point, mnt, sizeof(mount_list[mount_count].mount_point) - 1);
        mount_count++;
    }
    fclose(fp);
}

// help to look up a mount point by short name
const char* get_mount_point(const char *dev_name) {
    char expected_path[300];
    // devices are exposed under /dev/ in user-space
    snprintf(expected_path, sizeof(expected_path), "/dev/%s", dev_name);

    for (int i = 0; i < mount_count; i++) {
        if (strcmp(mount_list[i].device, expected_path) == 0) {
            return mount_list[i].mount_point;
        }
    }
    return ""; // return empty string if not mounted
}

// help to read integer values from a sysfs attribute path
long long read_sysfs_value(const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) return -1;

    long long value = 0;
    if (fscanf(fp, "%lld", &value) != 1) {
        value = -1;
    }
    fclose(fp);
    return value;
}

// help to check if a specific file exists
int file_exists(const char *path) {
    return access(path, F_OK) == 0;
}

// printing time
void print_device_info(const char *dev_name, const char *prefix, const char *lookup_name) {
    char path[512];

    // read size in 512 byte sectors
    snprintf(path, sizeof(path), "%s/%s/size", SYS_BLOCK, dev_name);
    long long sectors = read_sysfs_value(path);
    if (sectors < 0) return;
    double size_gb = (double)(sectors * 512) / (1024 * 1024 * 1024);

    // read removable flag
    snprintf(path, sizeof(path), "%s/%s/removable", SYS_BLOCK, dev_name);
    long long removable = read_sysfs_value(path);
    if (removable < 0) removable = 0;

    // get the mount point if it exists
    const char *mount_point = get_mount_point(lookup_name);

    // print formatted name with its size, and mount point, etc
    char formatted_name[256];
    snprintf(formatted_name, sizeof(formatted_name), "%s%s", prefix, lookup_name);
    printf("%-20s %-8lld %-10.1fG %s\n", formatted_name, removable, size_gb, mount_point);
}

int main(void) {
    // populate the mount lookup table first
    load_mount_points();

    DIR *dir = opendir(SYS_BLOCK);
    if (!dir) {
        perror("failed to open " SYS_BLOCK);
        return EXIT_FAILURE;
    }

    struct dirent *entry;
    printf("%-20s %-8s %-10s %s\n", "NAME", "RM", "SIZE", "MOUNTPOINT");

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') continue;

        // skip virtual loop and ram devices
        if (strncmp(entry->d_name, "loop", 4) == 0 || strncmp(entry->d_name, "ram", 3) == 0) {
            continue;
        }

        // only look at root-level physical drives
        char dev_check[512];
        snprintf(dev_check, sizeof(dev_check), "%s/%s/device", SYS_BLOCK, entry->d_name);
        if (!file_exists(dev_check)) {
            continue;
        }

        // print the Parent Drive
        print_device_info(entry->d_name, "", entry->d_name);

        // scan inside this drive's folder for partitions
        char parent_path[512];
        snprintf(parent_path, sizeof(parent_path), "%s/%s", SYS_BLOCK, entry->d_name);
        DIR *subdir = opendir(parent_path);

        if (subdir) {
            struct dirent *sub_entry;
            while ((sub_entry = readdir(subdir)) != NULL) {
                if (sub_entry->d_name[0] == '.') continue;

                // partitions always contain a start file
                char part_check[512];
                snprintf(part_check, sizeof(part_check), "%s/%s/%s/start", SYS_BLOCK, entry->d_name, sub_entry->d_name);

                if (file_exists(part_check)) {
                    char sub_dev_path[512];
                    snprintf(sub_dev_path, sizeof(sub_dev_path), "%s/%s", entry->d_name, sub_entry->d_name);

                    // print the partition with its true base name
                    print_device_info(sub_dev_path, "└─", sub_entry->d_name);
                }
            }
            closedir(subdir);
        }
    }

    closedir(dir);
    return EXIT_SUCCESS;
}
