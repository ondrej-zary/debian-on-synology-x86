#!/bin/sh
# POWER LED = on
echo -n "-4" >/dev/ttyS0
# STATUS LED = blinking green
echo -n "-9" >/dev/ttyS0
