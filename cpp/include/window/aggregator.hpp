#pragma once
#include <cmath>
#include <map>
#include <string>
#include <vector>
namespace windowing {
struct Event { std::string group; long long timestamp; double value; };
struct Stats { unsigned long long count; double sum,min,max; Stats():count(0),sum(0),min(0),max(0){} bool add(double v){if(!std::isfinite(v)||count==1000000000ULL)return false; if(count==0)min=max=v;else{if(v<min)min=v;if(v>max)max=v;} if(!std::isfinite(sum+v))return false;sum+=v;++count;return true;} double mean()const{return count?sum/static_cast<double>(count):0;} };
struct Key {std::string group; long long bucket; bool operator<(const Key&o)const{return group!=o.group?group<o.group:bucket<o.bucket;}};
inline bool aggregate(const std::vector<Event>& events,unsigned window_seconds,std::map<Key,Stats>& result){
 if(window_seconds==0||window_seconds>31536000)return false;
 std::map<Key,Stats> staged;
 for(std::size_t i=0;i<events.size();++i){const Event&e=events[i];if(e.group.empty()||e.group.size()>128||e.timestamp<0||!std::isfinite(e.value))return false;Key k={e.group,e.timestamp/static_cast<long long>(window_seconds)};if(!staged[k].add(e.value))return false;}
 result.swap(staged);return true;
}
}
