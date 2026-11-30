#ifndef OMG_DDS_CORE_VALUE_HPP_
#define OMG_DDS_CORE_VALUE_HPP_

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



namespace dds
{
namespace core
{
template <typename D>
class Value;
}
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
\
\
\
\

template <typename D>
class dds::core::Value
{
protected:
    Value();
    Value(const Value& p) = default;   
    Value(Value&& p) = default;   

public:
     \
\
\


     \
\
\
\

    template <typename ARG>
    Value(const ARG& arg);

     \
\
\
\
\

    template <typename ARG1, typename ARG2>
    Value(const ARG1& arg1, const ARG2& arg2);

     \
\
\
\
\
\

    template <typename ARG1, typename ARG2, typename ARG3>
    Value(const ARG1& arg1, const ARG2& arg2, const ARG3& arg3);

     \
\
\
\
\
\
\

    template <typename ARG1, typename ARG2, typename ARG3, typename ARG4>
    Value(const ARG1& arg1, const ARG2& arg2, const ARG3& arg3, const ARG4& arg4);

     \
\
\
\
\
\
\
\

    template <typename ARG1, typename ARG2, typename ARG3, typename ARG4, typename ARG5>
    Value(const ARG1& arg1, const ARG2& arg2, const ARG3& arg3, const ARG4& arg4, const ARG5& arg5);

     \
\
\
\
\
\
\
\
\

    template <typename ARG1, typename ARG2, typename ARG3, typename ARG4, typename ARG5, typename ARG6>
    Value(const ARG1& arg1, const ARG2& arg2, const ARG3& arg3, const ARG4& arg4, const ARG5& arg5, const ARG6& arg6);
     

public:
     
    ~Value() = default;
     

public:
     \
\
\

    Value& operator=(const Value& other);

     \
\
\

    Value& operator=(Value&& other);

     \
\
\
\
\

    bool operator==(const Value& other) const;

     \
\
\
\
\

    bool operator !=(const Value& other) const;

public:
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

    D* operator->();

     
    const D* operator->() const;

     \
\
\
\
\

    const D& delegate() const;
    D& delegate();
    operator D& ();
    operator const D& () const;
     

protected:
    D d_;
};


#endif  
