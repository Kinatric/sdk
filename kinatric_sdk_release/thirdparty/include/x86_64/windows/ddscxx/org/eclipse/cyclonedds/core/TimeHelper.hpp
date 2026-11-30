 \
\
\
\
\
\
\
\
\
\



 \
\
\
\
\
\


#ifndef CYCLONEDDS_CORE_TIME_HELPER_HPP_
#define CYCLONEDDS_CORE_TIME_HELPER_HPP_

#include <sstream>
#include <dds/dds.h>
#include <org/eclipse/cyclonedds/core/ReportUtils.hpp>

#define MS 1000
#define MiS 1000000
#define NS 1000000000

namespace org
{
namespace eclipse
{
namespace cyclonedds
{
namespace core
{
namespace timehelper
{


 \
\
\
\
\
\

template <typename TIMEISH>
bool is_valid_for_arithmetic(const TIMEISH& t)
{
    return (t.sec() != -1  
            && t.sec() != 0x7FFFFFFF  
            && t.nanosec() < 1000000000);   
}

 \
\
\
\
\
\
\
\
\
\
\

template <typename TIMEISH>
void validate(const TIMEISH& t, const char* context = "timehelper", const char* function = "validate")
{
    if(! is_valid_for_arithmetic<TIMEISH>(t))
    {
        std::stringstream message("dds::core::InvalidDataError");
        message << "Value invalid for arithmetic operations" << context << function
                << " seconds=" << t.sec() << " (" << std::hex << t.sec()
                << ") nanoseconds=" << t.nanosec() << " (" << std::hex << t.nanosec() << ")";
        ISOCPP_THROW_EXCEPTION(ISOCPP_ILLEGAL_OPERATION_ERROR, message.str().c_str());
    }
}

}
}
}
}
}

#endif  
