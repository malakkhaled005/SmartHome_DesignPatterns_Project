#ifndef ISUBJECT_H
#define ISUBJECT_H
//#include "observer/Iobserver.h"
#include <vector>
class Iobserver;
class ISubject {
    public:
        virtual void attach(Iobserver* observer) = 0;
        virtual void detach(Iobserver* observer) = 0;
        virtual void notify() = 0;
        virtual ~ISubject() = default;   
};

#endif