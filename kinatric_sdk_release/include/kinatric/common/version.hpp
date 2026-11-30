 
 
 
#pragma once
#include <string>  
 
 
#if defined(_MSC_VER) && defined(_ITERATOR_DEBUG_LEVEL) && _ITERATOR_DEBUG_LEVEL != 0
 
#error "Kinatric SDK prebuilt DDS uses Release C++ ABI: select Release or RelWithDebInfo (/MD)"
#endif
namespace kinatric {
 
inline constexpr const char *kSdkVersion = "2.3.0";
 
inline constexpr const char *kCompany = "Chengdu NavBot Technology Co., Ltd.";
}  
