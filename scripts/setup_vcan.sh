# load virtual CAN driver vcan
sudo modprobe vcan
# add virtual can port
sudo ip link add dev vcan0 type vcan
# turn on interface
sudo ip link set vcan0 up