#!/bin/sh
if [ "$1" = "reboot" ]; then
	echo -n "-C" >/dev/ttyS0
fi
