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

#ifndef OMG_DDS_CORE_XTYPES_T_TYPE_PROVIDER_HPP_
#define OMG_DDS_CORE_XTYPES_T_TYPE_PROVIDER_HPP_

#include <dds/core/xtypes/DynamicType.hpp>

namespace dds
{
namespace core
{
namespace xtypes
{

template <typename DELEGATE>
class TTypeProvider;

}
}
}

 \
\

template <typename DELEGATE>
class dds::core::xtypes::TTypeProvider
{
public:
     \
\
\

    static DynamicType load_type(const std::string& uri);

     \
\
\

    static std::vector<DynamicType> load_types(const std::string& uri);

     \
\

    static DynamicType load_type(const std::string& uri, const std::string& name);
};


#endif  
