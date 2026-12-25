#ifndef STATUS_H_
#define STATUS_H_

#include <string>

class Robot;

class Status {
public:
    virtual ~Status() = default;
    virtual Status* Clone() const = 0;
    virtual void Update(Robot*);
    virtual void Merge(Status*);
    virtual bool IsFinish() const = 0;
    virtual std::string Code() const = 0;
};

#endif