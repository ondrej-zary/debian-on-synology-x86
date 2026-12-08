#!/bin/sh

PREREQ=""
prereqs()
{
 echo "$PREREQ"
}
case $1 in
# get pre-requisites
prereqs)
 prereqs
 exit 0
 ;;
esac

LED_BASE="/sys/class/leds/synology:green"
SATA_BASE="/dev/disk/by-path/pci-0000:00:1f.2"

echo blkdev >"$LED_BASE":hdd1/trigger
echo "$SATA_BASE"-ata-1 >"$LED_BASE":hdd1/link_dev_by_path 2>/dev/null && echo 1 >"$LED_BASE":hdd1/invert

echo blkdev >"$LED_BASE":hdd2/trigger
echo "$SATA_BASE"-ata-2 >"$LED_BASE":hdd2/link_dev_by_path 2>/dev/null && echo 1 >"$LED_BASE":hdd2/invert

echo blkdev >"$LED_BASE":hdd3/trigger
echo "$SATA_BASE"-ata-3 >"$LED_BASE":hdd3/link_dev_by_path 2>/dev/null && echo 1 >"$LED_BASE":hdd3/invert

echo blkdev >"$LED_BASE":hdd4/trigger
echo "$SATA_BASE"-ata-4 >"$LED_BASE":hdd4/link_dev_by_path 2>/dev/null && echo 1 >"$LED_BASE":hdd4/invert
