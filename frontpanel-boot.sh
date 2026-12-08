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

# POWER LED = on
echo -n "-4" >/dev/ttyS0
# STATUS LED = blinking green
echo -n "-9" >/dev/ttyS0
