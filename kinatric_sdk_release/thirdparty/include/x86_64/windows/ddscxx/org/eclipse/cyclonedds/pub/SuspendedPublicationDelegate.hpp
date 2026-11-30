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


#ifndef CYCLONEDDS_PUB_SUSPENDED_PUBBLICATIONS_DELEGATE_HPP_
#define CYCLONEDDS_PUB_SUSPENDED_PUBBLICATIONS_DELEGATE_HPP_

#include <dds/pub/Publisher.hpp>


namespace org
{
namespace eclipse
{
namespace cyclonedds
{
namespace pub
{


 
class SuspendedPublicationDelegate
{
public:
    SuspendedPublicationDelegate(const dds::pub::Publisher& pub);
    ~SuspendedPublicationDelegate();

    void resume();

    bool operator ==(const SuspendedPublicationDelegate& other) const;

private:
    dds::pub::Publisher pub;
    bool resumed;
};

}
}
}
}

#endif  
