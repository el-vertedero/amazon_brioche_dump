#!/bin/sh
function do_switch() {
    echo -n "none" > /sys/kernel/config/usb_gadget/g1/UDC
    sleep 2
    echo -n "$1" > /sys/kernel/config/usb_gadget/g1/UDC
}


usb_status=$1
usb0="11201000.usb"
usb1="11281000.usb"
usb_port=$(cat /sys/kernel/config/usb_gadget/g1/UDC)

# Proto device use USB port SP2T switch(TSU6111ARSVR) to detect accessories of Micro USB.
# It is proto device if ping TSU6111ARSVR(i2c address 0x25) success.
switch_ic_id="$(/usr/sbin/i2cget -f -y 1 0x25 0x01)"
ping_status=$?
if [ "$ping_status" == "0" ]; then
    sleep 0.5
    # TSU6111ARSVR i2c address: 0x25. Device Type 1 reg: 0x0a, bit2=1 is USB, bit3=1 is UART.
    type=$(/usr/sbin/i2cget -f -y 1 0x25 0x0a)
    usb1_type=$((type&0x0C))
    # If Non USB connected or disconnected to Micro USB will not switch USB port.
    if [ "$usb1_type" == "8" -o "$usb_port" == "$usb0" -a "$usb1_type" == "0" ]; then
        exit 0
    fi

    # Non Type-C USB(usb1) connected
    if [ "$usb_status" == "connected" ]; then
        do_switch $usb1
    else
        do_switch $usb0
    fi
else
    # Non Type-C USB(usb0) connected
    if [ "$usb_status" == "connected" ]; then
        do_switch $usb0
    else
        if [ "$usb_port" == "$usb1" ]; then
            exit 0
        fi
        do_switch $usb1
    fi
fi