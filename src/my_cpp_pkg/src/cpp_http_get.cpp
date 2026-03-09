#include "my_cpp_file.h"
class Download 
{
private:

public:
    void download(const std::string& host,const std::string& path,const std::function<void(const std::string&,const std::string&)>& call_back_word_count)
    {
        std::cout<<"线程"<<std::this_thread::get_id()<<std::endl;
        httplib::Client client(host);
        auto response=client.Get(path);
        if (response && response->status==200 )//判断调用回调函数，不满足则不把参数传入
        {
            std::cout<<"收到网页回复"<<std::endl;            
            call_back_word_count(path,response->body);
        }
    }
    void start_download(const std::string& host,const std::string& path,const std::function<void(const std::string&,const std::string&)>& call_back_word_count)
    {
        auto download_func=std::bind(&Download::download,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);//bind的第二位本来是填一个能够指向一个实例化对象的指针的，这里由于是调用自己，所以用this，也就是说，this指向的是对象本身
        std::thread thread(download_func,host,path,call_back_word_count);//这里thread其实是把后面三个参数传给了第一个，然而作为成员函数，在调用时存在第一个隐藏参数，但thread并不会帮你完成，因此，用bind去包装一下，让那个参数被传进去
        thread.detach();//因为thread默认在主线程，需要将其分离，不然主线程进行不下去
    }   
};
int main()
{
    auto d =Download();
    auto word_count =[](const std::string& path,const std::string& result)->void
    {
        std::cout<<"下载完成"<<"["<<path<<"]"<<"<"<<result.length()<<">"<<result.substr(0,3)<<std::endl;

    };
    
    d.start_download("http://127.0.0.1:8000","/book1.txt",word_count);
    d.start_download("http://127.0.0.1:8000","/book2.txt",word_count);
    d.start_download("http://127.0.0.1:8000","/book3.txt",word_count);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000*10));//this_thread都是辅助线程工具，这里防止主线程结束，分线程未结束，导致空/野指针，于是将主线程强制挂起等待
    return 0;
}
