#!/usr/bin/python3
import rclpy
from rclpy.node import Node
class my_node(Node):
    def __init__(self):
        super().__init__("py_test")
        self.counter_=0
        self.get_logger().info("hello world")
        self.create_timer(1.0,self.timer_callback)
    def timer_callback(self):
        self.counter_+=1
        self.get_logger().info(f"hello{self.counter_}")
def main(args=None):
    rclpy.init(args=args)#类似电脑开机，这里是打开ros环境
#////////////////具体实现////////////////
    node=my_node()#创建节点
#///////////////////////////////    
    rclpy.spin(node)
    rclpy.shutdown()#类似电脑关机
if __name__=="__main__":#用于终端调用，关闭ros环境
    main()
