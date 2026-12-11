#include "window/aggregator.hpp"
#include <cassert>
int main(){std::vector<windowing::Event> e={{"a",1,2.0},{"a",9,4.0},{"a",10,8.0}};std::map<windowing::Key,windowing::Stats> r;assert(windowing::aggregate(e,10,r));assert(r.size()==2);assert(r.begin()->second.count==2);assert(r.begin()->second.mean()==3.0);e.push_back({"",11,1});assert(!windowing::aggregate(e,10,r));assert(r.size()==2);assert(!windowing::aggregate(e,0,r));}
