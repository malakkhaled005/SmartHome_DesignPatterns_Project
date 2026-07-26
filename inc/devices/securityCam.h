#ifndef SECURITYCAM_H
#define SECURITYCAM_H
#include "../composite/SH_device.h"
#include "../observer/Iobserver.h"

class securityCam: public SH_device, public Iobserver{
    protected :
        bool isRecording;
    public :
        securityCam(const std::string& devicename);
        void startRecording();
        void stopRecording();
        void update(ISubject* subject) override;
        std::string getStatus() const override;
        ~securityCam() = default;

};

#endif

