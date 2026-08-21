#pragma once
#include <iostream>
#include <stdexcept>
#define CHECK(x) do{if(!(x))throw std::runtime_error(std::string("CHECK failed: ")+ #x);}while(0)
inline int report(const char*n,void(*fn)()){try{fn();std::cout<<n<<": PASS\n";return 0;}catch(const std::exception&e){std::cerr<<n<<": FAIL: "<<e.what()<<"\n";return 1;}}
