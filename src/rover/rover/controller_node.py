#!/usr/bin/env python3

# Basic node for acting as a CLI controller for rover functinoality import rclpy
import rclpy
from rclpy.node import Node

from pynput import keyboard

from std_msgs.msg import Float32
from std_msgs.msg import String
from geometry_msgs.msg import Twist


class Controller(Node):

    def __init__(self):
        super().__init__('controller')
        self.direction_publisher_ = self.create_publisher(Twist, 'direction', 10)
        self.armBase_publisher = self.create_publisher(Float32, 'joint/armBase/power', 10)
        self.shoulder_publisher = self.create_publisher(Float32, 'joint/shoulder/power', 10)
        self.elbow_publisher = self.create_publisher(Float32, 'joint/elbow/power', 10)
        self.forearm_publisher = self.create_publisher(Float32, 'joint/forearm/power', 10)
        self.hand_publisher = self.create_publisher(Float32, 'joint/hand/power', 10)
        self.vector_ = Twist() # Desired vector

        # Setup default vector
        self.vector_.linear.x = self.vector_.linear.y = self.vector_.linear.z = 0.0 
        self.vector_.angular.x = self.vector_.angular.y = self.vector_.angular.z = 0.0 
        self.direction_publisher_.publish(self.vector_)

    def on_press(self, key):
        msg = None
        if key == keyboard.KeyCode.from_char("w"):
            self.vector_.linear.x = -1.0
        if key == keyboard.KeyCode.from_char("a"):
            self.vector_.linear.y = -1.0
        if key == keyboard.KeyCode.from_char("s"):
            self.vector_.linear.x = 1.0
        if key == keyboard.KeyCode.from_char("d"):
            self.vector_.linear.y = 1.0

        # arm base motor
        if key == keyboard.KeyCode.from_char("e"):
            msg = Float32()
            msg.data = -0.5
            self.armBase_publisher.publish(msg)
        if key == keyboard.KeyCode.from_char("r"):
            msg = Float32()
            msg.data = 0.5
            self.armBase_publisher.publish(msg)

        # shoulder motor
        # if key == keyboard.KeyCode.from_char("f"):
        #     msg = Float32()
        #     msg.data = -0.5
        #     self.shoulder_publisher.publish(msg)
        # if key == keyboard.KeyCode.from_char("g"):
        #     msg = Float32()
        #     msg.data = 0.5
        #     self.shoulder_publisher.publish(msg)

        # # elbow motor
        # if key == keyboard.KeyCode.from_char("v"):
        #     msg = Float32()
        #     msg.data = -0.5
        #     self.elbow_publisher.publish(msg)
        # if key == keyboard.KeyCode.from_char("b"):
        #     msg = Float32()
        #     msg.data = 0.5
        #     self.elbow_publisher.publish(msg)

        # # forearm motor
        # if key == keyboard.KeyCode.from_char("t"):
        #     msg = Float32()
        #     msg.data = -0.5
        #     self.elbow_publisher.publish(msg)
        # if key == keyboard.KeyCode.from_char("y"):
        #     msg = Float32()
        #     msg.data = 0.5
        #     self.elbow_publisher.publish(msg)


        print("Send packet " + str(msg))

        # self.direction_publisher_.publish(self.vector_)
        pass

    def on_release(self, key):
        # I am lazy, prob reset only for lifted key
        self.vector_.linear.x = self.vector_.linear.y = self.vector_.linear.z = 0.0 
        self.vector_.angular.x = self.vector_.angular.y = self.vector_.angular.z = 0.0 
        msg = Float32()
        msg.data = 0.0
        self.armBase_publisher.publish(msg)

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