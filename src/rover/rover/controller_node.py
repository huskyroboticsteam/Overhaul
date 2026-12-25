#!/usr/bin/env python3

# Basic node for acting as a CLI controller for rover functinoality import rclpy
import rclpy
from rclpy.node import Node

from pynput import keyboard
from math import atan2, pi
from std_msgs.msg import String, Float32
from mc.msg import JointPowerRequest


class Controller(Node):
    direction_keys = {"w", "a", "s", "d"}
    drive_test = {"e", "r"}

    def __init__(self):
        super().__init__('controller')
        self.swerve_bl_pub = self.create_publisher(JointPowerRequest, '/joint/swerve_bl/position', 10)
        self.swerve_br_pub = self.create_publisher(JointPowerRequest, '/joint/swerve_br/position', 10)
        self.swerve_fl_pub = self.create_publisher(JointPowerRequest, '/joint/swerve_fl/position', 10)
        self.swerve_fr_pub = self.create_publisher(JointPowerRequest, '/joint/swerve_fr/position', 10)
        # I just want to iterate thorugh these as easily as possible
        self.swerve_publishers = [self.swerve_bl_pub , self.swerve_br_pub , self.swerve_fl_pub , self.swerve_fr_pub ]

        self.drive_bl_pub = self.create_publisher(Float32, '/joint/drive_bl/power', 10)
        self.drive_br_pub = self.create_publisher(Float32, '/joint/drive_br/power', 10)
        self.drive_fl_pub = self.create_publisher(Float32, '/joint/drive_fl/power', 10)
        self.drive_fr_pub = self.create_publisher(Float32, '/joint/drive_fr/power', 10)
        self.drive_publishers = [self.drive_bl_pub , self.drive_br_pub , self.drive_fl_pub , self.drive_fr_pub ]

        self.desired_direction_ = 0.0

        self.x = 0.0
        self.y = 0.0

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
            if char == "w":
                self.x = 1.0
            if char == "a":
                self.y = 1.0
            if char == "s":
                self.x = -1.0
            if char == "d":
                self.y = -1.0

            angle = atan2(self.y, self.x)
            drive_speed = 10.0
            if angle > pi / 2:
                angle -= pi
                drive_speed = -drive_speed
            elif angle < -pi / 2:
                angle += pi
                drive_speed = -drive_speed

            swerveNewJointPowerRequest = JointPowerRequest()
            swerveNewJointPowerRequest.mode = 2
            swerveNewJointPowerRequest.power = angle
            for el in self.swerve_publishers:
                el.publish(swerveNewJointPowerRequest)

            driveNewJointPowerRequest = Float32()
            driveNewJointPowerRequest.data = drive_speed
            for el in self.drive_publishers:
                el.publish(driveNewJointPowerRequest)
            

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

    def on_release(self, key):
        char = getattr(key, "char", None)
        # I am lazy, prob reset only for lifted key
        swerveNewJointPowerRequest = JointPowerRequest()
        swerveNewJointPowerRequest.mode = 2
        swerveNewJointPowerRequest.power = 0.0

        driveNewJointPowerRequest = Float32()
        driveNewJointPowerRequest.data = 0.0

        if char in ("w", "s"):
            self.x = 0.0
        if char in ("a", "d"):
            self.y = 0.0
        # for el in self.swerve_publishers:
        #     el.publish(swerveNewJointPowerRequest)

        for el in self.drive_publishers:
            el.publish(driveNewJointPowerRequest)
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