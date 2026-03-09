#include "my_cpp_file.h"
class my_node: public rclcpp::Node
{
    private:
      rclcpp::TimerBase::SharedPtr timer_;
      int counter_;
      void call_back()
      {
        RCLCPP_INFO(this->get_logger(),"hello %d",counter_);
        counter_++;  
      }
    
    public:
        my_node(std::string name)
          :Node(name),counter_(0)
          {
            RCLCPP_INFO(this->get_logger(),"nothing");
            timer_=this->create_wall_timer(std::chrono::seconds(1),  
                                           std::bind(&my_node::call_back,this));
          }
};
int main(int argc,char **argv)
{
    rclcpp::init(argc,argv);
    std::shared_ptr<my_node> node=std::make_shared<my_node>("node");
    //RCLCPP_INFO(node->get_logger(),"foobar");
    rclcpp::spin(node);  
    rclcpp::shutdown();
}
