#!/bin/sh
make -C /media/disk/HTC/work/kernel M=`pwd` ARCH=arm CROSS_COMPILE=/media/disk/HTC/work/arm-eabi-4.6/bin/arm-eabi- $1
chmod 444 bcmdhd.ko
#adb remount
#adb push bcmdhd.ko /system/lib/modules/bcmdhd.ko 
#adb reboot
