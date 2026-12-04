#pragma once

class PID
{
    private:
        float kp, ki, kd;

    public:
        PID(float kp_, float ki_, float kd_)
        : kp(kp_), ki(ki_), kd(kd_) {}

        ~PID();

        float update(float erro);

        void set_kp(float novo_kp) {kp = novo_kp;}
        void set_ki(float novo_ki) {ki = novo_ki;}
        void set_kd(float novo_kd) {kd = novo_kd;}

        float get_kp() {return kp;}
        float get_ki() {return ki;}
        float get_kd() {return kd;}
};
