Running Debian on x86 Synology NAS
==================================

As DSM 6.2 is EoL (End of Life), older Synology NAS are out of support.  
To keep them updated, you can replace the DSM with a free Linux distribution, such as Debian.

Installing Debian on Synology DS411+ and DS411+II
-------------------------------------------------
1. Make Debian installer USB drive that works with serial console:

       $ mkdir debtmp && cd debtmp && 7z x ../debian-13.1.0-amd64-netinst.iso
       $ EDITOR isolinux/isolinux.cfg
               add "serial 1 115200" as first line
       $ EDITOR isolinux/txt.cfg isolinux/adtxt.cfg
               append " console=ttyS1,115200" to "append" line(s)
       $ xorriso -as mkisofs -r -J -joliet-long -l -cache-inodes -isohybrid-mbr /usr/lib/ISOLINUX/isohdpfx.bin -partition_offset 16 \
          -A "Debian 13.1.0 amd64 n" -b isolinux/isolinux.bin -c isolinux/boot.cat -no-emul-boot -boot-load-size 4 -boot-info-table \
          -o ../debian-13.1.0-amd64-serial.iso .
       $ cd .. && rm -r debtmp
       # dd if=debian-13.1.0-amd64-serial.iso of=/dev/sdX bs=512K oflag=direct status=progress

   You can also add VGA connector (see below) and use unmodified Debian installer.
2. Erase internal USB drive (backup using dd if you ever want to use DSM again) or remove it and use a external one.
3. Connect serial console, insert Debian installer USB drive and power on. You can connect to the console using e.g.:

       $ screen /dev/ttyXXX 115200

   You'll need to switch virtual consoles (to shell and back to installer) during install.  
   It's done by pressing Ctrl+A and then the number (1 to 4 - as seen in the first line).  
   Depending on the terminal used, it might require escaping the Ctrl+A sequence - e.g. (for screen) pressing Ctrl+A, then A again and then the number.
4. Choose "Install" in the boot menu. Configure software RAID as you wish but remember to create a partition (ext4) on
   "128.5 MB Synology Diskstation" drive and mount it as "/boot".
5. During "Installing base system" phase (around 80%), switch to shell and set (use the nano editor):

       MODULES=dep

   in /target/etc/initramfs-tools/initramfs.conf (wait until the file appears).
   Also mount /sys in target or update-initramfs will fail ("MODULES=dep" requires sysfs):

       # mount --bind /sys /target/sys

   This will reduce initramfs size so that /boot will not run out of space when kernel (linux-image) is updated later during install.
6. Before installing GRUB, switch to shell and replace /target/usr/lib/grub/i386-pc/biosdisk.mod with patched one.  
   Also make sure that the serial console is properly configured in /target/etc/default/grub:

       GRUB_CMDLINE_LINUX_DEFAULT="console=ttyS1,115200n8 console=tty0 quiet"

   Then switch back and install GRUB on the "128.5 MB Synology Diskstation" drive.  
7. Finish the installation procedure and reboot to Debian.

If you want the GRUB to work also on the VGA output, edit /etc/default/grub and replace:

    GRUB_TERMINAL=serial

with

    GRUB_TERMINAL_INPUT="console serial"
    GRUB_TERMINAL_OUTPUT="gfxterm serial"

Then run update-grub:

       # update-grub


**WARNING: Watch out for GRUB updates after install!**  
Remember to replace the biosdisk.mod in /usr/lib/grub/i386-pc/ with the pached one after each GRUB update and then run grub-install manually!


Making HDD LEDs work in Debian
------------------------------
Modules required for HDD LEDs to work:
1. gpio-ich - to access ICH9 GPIO pins (in-kernel but not shipped by Debian)
2. synology-x86 - to register specific ICH9 GPIO pins as LEDs
3. ledtrig-blkdev - to make the LEDs blink

To build the modules using DKMS:
1. Install the DKMS and linux-headers package:

       # apt install dkms linux-headers-amd64

2. Copy gpio-ich-1.0, ledtrig-blkdev-1.0 and synology-x86-1.0 directories to /usr/src:

       # cp -a gpio-ich-1.0 synology-x86-1.0 ledtrig-blkdev-1.0 /usr/src/
       # chown -R root:root /usr/src/gpio-ich-1.0 /usr/src/synology-x86-1.0 /usr/src/ledtrig-blkdev-1.0

3. Use DKMS to compile and install the modules:

       # /usr/lib/dkms/common.postinst gpio-ich 1.0
       # /usr/lib/dkms/common.postinst synology-x86 1.0
       # /usr/lib/dkms/common.postinst ledtrig-blkdev 1.0

To activate HDD LEDs early:
1. Add modules to /etc/initramfs-tools/modules:

       # echo leds-gpio >>/etc/initramfs-tools/modules
       # echo gpio-ich >>/etc/initramfs-tools/modules
       # echo synology-x86 >>/etc/initramfs-tools/modules
       # echo ledtrig-blkdev >>/etc/initramfs-tools/modules

2. Add script to activate LEDs:

       # install hdd-leds.sh /etc/initramfs-tools/scripts/init-premount/

3. Update the initramfs:

       # update-initramfs -u

To turn the LEDs amber on HDD error, add smartmontools script:

       # install 05hdd-leds-warning /etc/smartmontools/run.d/

Making front panel work in Debian
---------------------------------
1. Add initramfs script to make POWER LED on and STATUS LED blinking during boot:

       # install frontpanel-boot.sh /etc/initramfs-tools/scripts/init-premount/
       # update-initramfs -u

2. Add rc.local script to beep and make STATUS LED on when boot is complete:

       # install rc.local /etc/

3. Add systemd shutdown script to reset front panel on reboot:

       # install -d /usr/lib/systemd/system-shutdown/
       # install frontpanel-reboot.sh /usr/lib/systemd/system-shutdown/

MAC address
-----------
The MAC address is different when Debian is booted - 00:24:1d instead of the expected 00:11:32 address printed
on the label located on the rear side of the NAS.  
The 00:24:1d prefix suggests that the board was probably manufactured by GigaByte. Synology did not program
their MAC address into ethernet chip's EEPROM but load it on boot from the USB DOM.  
To get the Synology MAC, create a systemd link file /etc/systemd/network/10-mac.link:

    [Match]
    PermanentMACAddress=00:24:1d:xx:yy:zz
    
    [Link]
    MACAddress=00:11:32:uu:vv:ww

where PermanentMACAddress is the EEPROM address (as shown by "ip addr") and MACAddress is the label address.  
Changing MAC address this way will prevent systemd from renaming the interface to the "predictable" network interface name
so replace all occurances of enp3s0 with eth0 in /etc/network/interfaces.  
Then update the initramfs and reboot:

    # update-initramfs -u && reboot

DS411+/DS411+II BIOS limitations
--------------------------------
 - supports booting from USB devices ONLY (does NOT support booting from SATA)
 - does not have serial redirection support (you need VGA to see anything)
 - USB keyboard support is buggy ("f" character is inserted randomly - with some keyboards?)
 - int13 support is buggy, preventing GRUB2 from working

Boot order is:
 1. internal USB DOM
 2. lower external USB
 3. upper external USB

To boot from external drive, the internal USB DOM must be either disconnected or erased.  
There's no limit on USB device IDs - the BIOS will boot from any USB drive (not only f400:f400).

The BIOS int13 bug
------------------
The BIOS breaks when get_diskinfo_int13_extensions is called 16 times.  
All subsequent int13 disk accesses will fail.  
As GRUB opens and closes disks multiple times, biosdisk calls that function repeatedly,
resulting in failure before loading normal.mod.  
The funny thing: the bug disappears when an USB input device (keyboard or mouse) is connected.

Patch: https://gitlab.freedesktop.org/gnu-grub/grub/-/merge_requests/340

Debugging GRUB with serial console
----------------------------------
Debugging GRUB without VGA might seem impossible but it's not.  
The key is to add serial and terminal modules into first stage (core.img) and configure them.

 1. Run "grub-install -v" to get grub-mkimage parameters:

        # grub-install -v /dev/sdX | grep grub-mkimage

 2. Edit /boot/grub/i386-pc/load.cfg and prepend:

        serial --unit=1 --speed=115200
        terminal_input serial console
        terminal_output serial console

 3. Generate core.img by running grub-mkimage with parameters from step 1, appending 'serial' and 'terminal':

        # grub-mkimage --directory '/usr/lib/grub/i386-pc' --prefix '/boot/grub' --output '/boot/grub/i386-pc/core.img' --format 'i386-pc' \
          --compression 'auto' --config '/boot/grub/i386-pc/load.cfg' 'ext2' 'part_msdos' 'biosdisk' 'search_fs_uuid' 'serial' 'terminal'

 4. Install the generated core.img to the USB drive:

        # grub-bios-setup -d '/boot/grub/i386-pc' /dev/sdX


DS411+II hardware
------------------------
**PCB marking:** PN:08-06ADI4111 ADI41LI Ver:1.1  
DS411+ and DS411+II are the same, except for CPU.

**Interesting ICs:**

PCB marking | IC type
------------|--------
U3          | Lattice LC4064V-75TN100
U6          | ITE IT8720F
U17         | Microchip PIC16F883-I/SS

**Connectors:**

PCB marking | Connector usage
------------|----------------
JP1         | 3.3V UART
JP3         | ??? (unpopulated)
J1          | JTAG for U3 (unpopulated)
J2          | LPC
J3          | USB DOM (Disk On Module)
J4          | VGA

**JP1 (3.3V UART pinout):**

Pin | Signal
----|-------
1   | VCC (3.3V)
2   | GND
3   | N/C
4   | TX
5   | N/C
6   | RX

Parameters: 115200bps, 8 bits, no parity, 1 stop bit  
Connected to SIN2/SOUT2 of Super I/O (ttyS0 with Synology kernel, ttyS1 with unpatched kernel)  
**Synology GRUB and kernel are patched to swap serial ports!**

**J1 (JTAG for U3) pinout:**

Pin | Signal
----|-------
1   | VCC
2   | TDO
3   | TDI
4   | VCCO through 10K resistor
5   | N/C
6   | TMS
7   | GND
8   | TCK

**J2 (LPC) pinout:**

Pin | Signal
----|-------
1   | VIDVCC
2   | LFRAME#
3   | LAD0
4   | LRESET#
5   | LAD1
6   | ???
7   | LAD2
8   | N/C
9   | LAD3
10  | N/C
11  | GND
12  | N/C

**J3 (USB DOM) pinout:**

Pin | Signal
----|-------
1   | +5V
2   | +5V
3   | DATA-
4   | DATA-
5   | DATA+
6   | DATA+
7   | GND
8   | GND
9   | N/C
10  | N/C

Might look like two USB ports but it's just one - pins 3&4 and 5&6 are connected in parallel.

**J4 (VGA) pinout:**

Pin | Signal    | Note
----|-----------|-----
1   | RED       |
2   | RED GND   |
3   | GREEN     |
4   | GREEN GND | 
5   | BLUE      |
6   | BLUE GND  |
7   | +5V       |
8   | SDA       |
9   | HSYNC     | must be bridged
10  | SCL       |
11  | VSYNC     | must be bridged
12  | GND       |

The HSYNC and VSYNC signals are not connected because of a missing 6-pin component (probably ESD protection) near the front panel connector.  
Solder two thin wires to bridge the outer pads - as seen on the photo:
![](ds411+_vga_mod.jpg)

Use Insert key to enter BIOS SETUP (mostly useless).

**Front panel:**
 - HDD LEDs (dual green/amber with common GND) are controlled by ICH9 GPIO
 - LAN LED is controlled by NIC (HW)
 - POWER and STATUS LEDs are controlled by U17 (PIC)

**HDD LED GPIO pins:**

Function   | GPIO pin
-----------|---------
HDD1 green | 16
HDD1 amber | 18
HDD2 green | 20
HDD2 amber | 32
HDD3 green | 33
HDD3 amber | 34
HDD4 green | 49
HDD4 amber | 55

gpio-ich kernel module is needed to control ICH9 GPIO pins but it's not shipped by Debian.

Example to turn on HDD1 green LED:

    # gpioset -c 0 16=1

**POWER and STATUS LEDs, buttons:**

Power button, reset button, POWER and STATUS LEDs and various other features are controlled by U17 (Microchip PIC16F883).  
PIC is connected to SIN1/SOUT1 of Super I/O (ttyS1 with Synology kernel, ttyS0 with unpatched kernel).  
As PIC runs at 5V but Super I/O uses 3.3V levels, they're connected through a transistor-based level converter.
**Synology GRUB and kernel are patched to swap serial ports!**

The protocol matches mostly the protocol from newer Synology models with one exception: a minus character (0x2d) must be
prepended to each command or it will be ignored.  
It works without the minus character with Synology kernel because  
**THE SYNOLOGY KERNEL IS PATCHED TO PREPEND MINUS CHARACTER TO EACH WRITE!**
