ls /sys/class/leds/
# then, using the names you see (usually beaglebone:green:usr0..usr3):
for i in 0 1 2 3; do
    echo none > /sys/class/leds/beaglebone:green:usr$i/trigger
done
echo 1 > /dev/bbb_gpio
