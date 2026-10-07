#ifndef SAFEDEL_DEVICE_H
#define SAFEDEL_DEVICE_H

#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#define MAX_PARTS 128

enum bus { BUS_FILE, BUS_ATA, BUS_NVME, BUS_USB, BUS_MMC, BUS_LOOP, BUS_OTHER };

struct part {
    char  name[64];
    dev_t dev;
};

struct devinfo {
    char        path[PATH_MAX];    /* canonical path, e.g. /dev/sdb */
    char        syspath[PATH_MAX]; /* /sys/devices/... (block devices only) */
    char        name[NAME_MAX + 1];/* kernel name (sdb, nvme0n1) or file name */
    int         is_blockdev;
    dev_t       rdev;              /* block devices: device number */
    dev_t       st_dev;            /* regular files: identity (filesystem + inode) */
    ino_t       st_ino;
    uint64_t    size;              /* bytes */
    uint32_t    sector_size;       /* logical sector size in bytes */
    int         rotational;        /* 1 = spinning disk, 0 = flash, -1 = unknown */
    int         removable;
    int         read_only;
    enum bus    bus;
    char        model[128];
    char        serial[128];
    struct part parts[MAX_PARTS];
    int         nparts;
};

int         device_probe(const char *path, struct devinfo *d);
void        device_print(const struct devinfo *d);
/*
 * Returns 0 if the disk is safe to erase. With reason == NULL every problem is
 * printed to stderr; otherwise nothing is printed and the most important problem
 * is stored in reason.
 */
int         device_check_unused(const struct devinfo *d, char *reason, size_t len);
const char *bus_name(enum bus b);

/*
 * Confirm that fd (opened after the user confirmed) is still the very disk or
 * file that was probed and checked: same inode / device number, and for disks
 * the same sysfs path, model, serial and size, and still not in use.
 * Returns 0 if it matches, otherwise -1 with the reason in why.
 */
int         device_verify_fd(int fd, const struct devinfo *expected, char *why, size_t len);

#endif
