#!/usr/bin/env python3

# Basic node for acting as a CLI controller for rover functinoality import rclpy
import rclpy
from rclpy.node import Node

from pynput import keyboard

from std_msgs.msg import String
from geometry_msgs.msg import Twist
from mc.msg import JointPowerRequest


class Controller(Node):
    direction_keys = {"w", "a", "s", "d"}
    drive_test = {"e", "r"}

    def __init__(self):
        super().__init__('controller')
        self.direction_publisher_ = self.create_publisher(Twist, '/direction', 10)

        self.swerve_bl_pub = self.create_publisher(JointPowerRequest, '/joint/swerve_bl/position', 10)

        # Setup default vector
        self.vector_ = Twist() # Desired vector
        self.vector_.linear.x = self.vector_.linear.y = self.vector_.linear.z = 0.0 
        self.vector_.angular.x = self.vector_.angular.y = self.vector_.angular.z = 0.0 
        self.direction_publisher_.publish(self.vector_)
        self.desired_direction_ = 0.0

        initJointPowerRequest = JointPowerRequest()
        initJointPowerRequest.mode = 2
        initJointPowerRequest.power = 0.0
        self.swerve_bl_pub.publish(initJointPowerRequest)

    def on_press(self, key):
        char = getattr(key, "char", None)
        if None:
            print("Failed to fetch input data")
            return
        if char in self.direction_keys:
            if char == keyboard.KeyCode.from_char("w"):
                self.vector_.linear.x = -1.0
            if char == keyboard.KeyCode.from_char("a"):
                self.vector_.linear.y = -1.0
            if char == keyboard.KeyCode.from_char("s"):
                self.vector_.linear.x = 1.0
            if char == keyboard.KeyCode.from_char("d"):
                self.vector_.linear.y = 1.0
            self.direction_publisher_.publish(self.vector_)


        # Testing drive
        if char in self.drive_test:
            print("test")
            if char == "e":
                self.desired_direction_ = self.desired_direction_ + 1.0
            if char == "r":
                self.desired_direction_ = self.desired_direction_ - 1.0
            newJointPowerRequest = JointPowerRequest()
            newJointPowerRequest.mode = 2
            newJointPowerRequest.power = self.desired_direction_
            self.swerve_bl_pub.publish(newJointPowerRequest)


        print("Current vec " + str(self.vector_))

    def on_release(self, key):
        # I am lazy, prob reset only for lifted key
        self.vector_.linear.x = self.vector_.linear.y = self.vector_.linear.z = 0.0 
        self.vector_.angular.x = self.vector_.angular.y = self.vector_.angular.z = 0.0 
        pass

    


def main(args=None):
    rclpy.init(args=args)

    controller = Controller()

    listener = keyboard.Listener(
        on_press=controller.on_press,
        on_release=controller.on_release)

    listener.start()

    rclpy.spin(controller)

    # Destroy the node explicitly
    # (optional - otherwise it will be done automatically
    # when the garbage collector destroys the node object)
    controller.destroy_node()
    rclpy.shutdown()




if __name__ == '__main__':
    main()