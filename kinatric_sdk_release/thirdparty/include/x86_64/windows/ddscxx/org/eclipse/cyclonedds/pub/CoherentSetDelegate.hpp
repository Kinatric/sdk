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


#ifndef CYCLONEDDS_PUB_COHERENT_SET_DELEGATE_HPP_
#define CYCLONEDDS_PUB_COHERENT_SET_DELEGATE_HPP_

#include <dds/pub/Publisher.hpp>


namespace org
{
namespace eclipse
{
namespace cyclonedds
{
namespace pub
{


class OMG_DDS_API CoherentSetDelegate
{
public:
    CoherentSetDelegate(const dds::pub::Publisher& pub);
    ~CoherentSetDelegate();

    void end();

    bool operator ==(const CoherentSetDelegate& other) const;

private:
    dds::pub::Publisher pub;
    bool ended;
};

}
}
}
}

#endif  
