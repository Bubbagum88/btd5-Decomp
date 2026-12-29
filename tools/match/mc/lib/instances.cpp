// Template instances for libfind.py: names library code the game compiled itself.
#include <string>
#include <vector>
#include <map>
#include <set>
#include <list>
#include <deque>
#include <sstream>
#include <fstream>
#include <unordered_map>
#include <boost/shared_ptr.hpp>
#include <boost/format.hpp>
#include <boost/variant.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/signals2.hpp>
#include <boost/thread.hpp>
#include <boost/asio.hpp>
using namespace std;
template class std::vector<string>; template class std::vector<int>; template class std::vector<unsigned>; template class std::vector<float>; template class std::vector<double>; template class std::vector<char>; template class std::vector<unsigned char>; template class std::vector<bool>; template class std::vector<void*>; template class std::vector<unsigned long>; template class std::vector<unsigned short>;
template class std::vector<vector<int>>; template class std::vector<vector<string>>; template class std::vector<vector<float>>;
template class std::map<string,string>; template class std::map<string,int>; template class std::map<string,float>; template class std::map<string,bool>; template class std::map<string,void*>; template class std::map<int,int>; template class std::map<int,string>; template class std::map<int,void*>; template class std::map<unsigned long,void*>; template class std::map<unsigned long,vector<float>>; template class std::map<string,vector<string>>; template class std::map<string,unsigned long>; template class std::map<int,float>;
template class std::set<string>; template class std::set<int>; template class std::list<string>; template class std::list<void*>; template class std::deque<string>; template class std::deque<void*>; template class std::deque<int>;
template class std::unordered_map<string,string>; template class std::unordered_map<string,int>; template class std::unordered_map<string,void*>;
template class std::basic_stringstream<char>; template class std::basic_ostringstream<char>; template class std::basic_istringstream<char>; template class std::basic_ifstream<char>; template class std::basic_ofstream<char>; template class std::basic_fstream<char>;
template class boost::basic_format<char>;
string a(const string&f,unsigned x,int y,float z,const char*s,const string&t){return (boost::format(f)%x%y%z%s%t).str()+boost::lexical_cast<string>(y)+boost::lexical_cast<string>(z);}
int b(const string&s){return boost::lexical_cast<int>(s)+(int)boost::lexical_cast<float>(s)+(int)boost::lexical_cast<unsigned>(s);}
void c(boost::signals2::signal<void()>&s,void(*f)()){s.connect(f);s();}
void d(){boost::thread t(&d);t.join();boost::mutex m;boost::unique_lock<boost::mutex> l(m);boost::condition_variable v;v.wait(l);boost::this_thread::sleep(boost::posix_time::milliseconds(5));}
void e(boost::asio::io_service&i){boost::asio::ip::tcp::socket s(i);boost::asio::ip::tcp::resolver r(i);boost::asio::ip::tcp::resolver::query q("a","b");boost::asio::connect(s,r.resolve(q));i.run();boost::asio::ip::udp::socket u(i);u.close();}
