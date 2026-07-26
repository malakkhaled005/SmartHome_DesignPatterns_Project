#ifndef IOBSERVER_H
#define IOBSERVER_H
//#include "observer/Isubject.h"- circular include.
class ISubject;
class Iobserver {
    public:
        virtual void update(ISubject* subject) = 0;
        virtual ~Iobserver() = default;   
};

#endif