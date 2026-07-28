/********************************************************
文件注释
文件名称:Time.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef ICE_UTIL_TIME_H
#define ICE_UTIL_TIME_H


#include "base/BdhConfig.h"

// #ifndef _WIN32
// #   include <sys/time.h>
// #endif


namespace IceUtilCs
{

class NCUTIL_API Time
{
public:
    Time();

    // No copy constructor and assignment operator necessary. The
    // automatically generated copy constructor and assignment
    // operator do the right thing.

    enum Clock { Realtime, Monotonic };
    static Time now(Clock = Realtime);
    static Time seconds(Int64);
    static Time milliSeconds(Int64);
    static Time microSeconds(Int64);

    //dj20110424
    static NCT_int32 getTimeStampSeconds();
    static Int64 getTimeStampMilliSeconds();
    //dj20110424

#ifndef _WIN32
    operator timeval() const;
#endif

    Int64 toSeconds() const;
    Int64 toMilliSeconds() const;
    Int64 toMicroSeconds() const;

    NCT_double toSecondsDouble() const;
    NCT_double toMilliSecondsDouble() const;
    NCT_double toMicroSecondsDouble() const;

    std::string toDateTime() const;
    std::string toDuration() const;

    Time operator-() const
    {
        return Time(-_usec);
    }

    Time operator-(const Time& rhs) const
    {
        return Time(_usec - rhs._usec);
    }

    Time operator+(const Time& rhs) const
    {
        return Time(_usec + rhs._usec);
    }

    Time& operator+=(const Time& rhs)
    {
        _usec += rhs._usec;
        return *this;
    }

    Time& operator-=(const Time& rhs)
    {
        _usec -= rhs._usec;
        return *this;
    }

    bool operator<(const Time& rhs) const
    {
        return _usec < rhs._usec;
    }

    bool operator<=(const Time& rhs) const
    {
        return _usec <= rhs._usec;
    }

    bool operator>(const Time& rhs) const
    {
        return _usec > rhs._usec;
    }

    bool operator>=(const Time& rhs) const
    {
        return _usec >= rhs._usec;
    }

    bool operator==(const Time& rhs) const
    {
        return _usec == rhs._usec;
    }

    bool operator!=(const Time& rhs) const
    {
        return _usec != rhs._usec;
    }

    NCT_double operator/(const Time& rhs) const
    {
        return (NCT_double)_usec / (NCT_double)rhs._usec;
    }

    Time& operator*=(NCT_int32 rhs)
    {
        _usec *= rhs;
        return *this;
    }

    Time operator*(NCT_int32 rhs) const
    {
        Time t;
        t._usec = _usec * rhs;
        return t;
    }

    Time& operator/=(NCT_int32 rhs)
    {
        _usec /= rhs;
        return *this;
    }

    Time operator/(NCT_int32 rhs) const
    {
        Time t;
        t._usec = _usec / rhs;
        return t;
    }

    Time& operator*=(Int64 rhs)
    {
        _usec *= rhs;
        return *this;
    }

    Time operator*(Int64 rhs) const
    {
        Time t;
        t._usec = _usec * rhs;
        return t;
    }

    Time& operator/=(Int64 rhs)
    {
        _usec /= rhs;
        return *this;
    }

    Time operator/(Int64 rhs) const
    {
        Time t;
        t._usec = _usec / rhs;
        return t;
    }

    Time& operator*=(NCT_double rhs)
    {
        _usec = static_cast<Int64>(static_cast<NCT_double>(_usec) * rhs);
        return *this;
    }

    Time operator*(NCT_double rhs) const
    {
        Time t;
        t._usec = static_cast<Int64>(static_cast<NCT_double>(_usec) * rhs);
        return t;
    }

    Time& operator/=(NCT_double rhs)
    {
        _usec = static_cast<Int64>(static_cast<NCT_double>(_usec) / rhs);
        return *this;
    }

    Time operator/(NCT_double rhs) const
    {
        Time t;
        t._usec = static_cast<Int64>(static_cast<NCT_double>(_usec) / rhs);
        return t;
    }

private:
    Time(Int64);

    Int64 _usec;
};

NCUTIL_API std::ostream& operator<<(std::ostream&, const Time&);

} // End namespace IceUtil


#endif

