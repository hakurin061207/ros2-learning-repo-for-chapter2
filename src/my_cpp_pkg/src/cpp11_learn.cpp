#include "my_cpp_file.h"
class file_save : public rclcpp::Node
{
    private:
        std::string name;
        
    public:
        file_save(const std::string& name)
        :
        Node(name),name(name)
        {

        }
        void my_member_func(const int& age)
        {
            
            std::cout<<"这个节点"<<age<<"岁"<<std::endl;
              
        }

};
class sub_file_save : public file_save
{
    private:
        std::string name;
    public:
        sub_file_save(const std::string& name)
        :
        file_save(name),name(name)
        {
            RCLCPP_INFO(this->get_logger(),"i am %s",this->name.c_str());
            my_member_func(10);
        }
    
};
void my_free_func(const int& age)
{
    std::cout<<"这个节点"<<age<<"岁"<<std::endl;
}
auto my_lambda_func = [](const int& age)->void
    {
        std::cout<<"这个节点"<<age<<"岁"<<std::endl;
    };

int main(int argc,char **argv)
{
    rclcpp::init(argc,argv);
    std::string name = "node2233";
    auto my_file = std::make_shared<file_save>(name);
    auto p1 = std::make_shared<rclcpp::Node>("node_node");
    std::cout<<p1.get()<<p1.use_count()<<std::endl;
    auto p2 = std::make_shared<rclcpp::Node>("node_22333");
    std::cout<<p2.get()<<p2.use_count()<<std::endl;
    p1.reset();
    std::cout<<p1.get()<<p1.use_count()<<std::endl;
    std::cout<<p2.get()<<p2.use_count()<<std::endl;
    my_file->my_member_func(100);
    my_lambda_func(100);
    std::function<void(const int&)> save1 = my_free_func;
    std::function<void(const int&)> save2 = my_lambda_func;
    std::function<void(const int&)> save3 = std::bind(&file_save::my_member_func,my_file,std::placeholders::_1);
    save3(100);
    rclcpp::spin(my_file);
    rclcpp::shutdown();
    return 0;
}