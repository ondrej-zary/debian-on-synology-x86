#!/bin/sh
echo blkdev >/sys/class/leds/synology\:green\:hdd1/trigger
echo 1 >/sys/class/leds/synology\:green\:hdd1/invert
echo /dev/disk/by-path/pci-0000:00:1f.2-ata-1 >/sys/class/leds/synology\:green\:hdd1/link_dev_by_path

echo blkdev >/sys/class/leds/synology\:green\:hdd2/trigger
echo 1 >/sys/class/leds/synology\:green\:hdd2/invert
echo /dev/disk/by-path/pci-0000:00:1f.2-ata-2 >/sys/class/leds/synology\:green\:hdd2/link_dev_by_path

echo blkdev >/sys/class/leds/synology\:green\:hdd3/trigger
echo 1 >/sys/class/leds/synology\:green\:hdd3/invert
echo /dev/disk/by-path/pci-0000:00:1f.2-ata-3 >/sys/class/leds/synology\:green\:hdd3/link_dev_by_path

echo blkdev >/sys/class/leds/synology\:green\:hdd4/trigger
echo 1 >/sys/class/leds/synology\:green\:hdd4/invert
echo /dev/disk/by-path/pci-0000:00:1f.2-ata-4 >/sys/class/leds/synology\:green\:hdd4/link_dev_by_path
