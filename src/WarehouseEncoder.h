#ifndef WAREHOUSE_ENCODER_H
#define WAREHOUSE_ENCODER_H
#endif

#include <Arduino.h>
#include <P1AM.h>

class WarehouseEncoder {
    private: 
        int modInput;
        int modOutput; 
        int pinDir1;
        int pinDir2;
        int pinEncoder; 
        int pulseCount;
        bool prevState;
        int dir;
        int pinLimitSwitch; 

    public: 
        WarehouseEncoder(int mInput, int mOutput, int pDir1, int pDir2, int pE, int sw): modInput(mInput), modOutput(mOutput),pinDir1(pDir1), pinDir2(pDir2), pinEncoder(pE), pulseCount(0), prevState(false), dir(1), pinLimitSwitch(sw) {;}

        void moveDir1(){
            P1.writeDiscrete(true, modOutput, pinDir1);
            P1.writeDiscrete(false, modOutput, pinDir2);
            dir = -1;
        }
        
        void moveDir2(){
            P1.writeDiscrete(false, modOutput, pinDir1);
            P1.writeDiscrete(true, modOutput, pinDir2);
            dir = 1;
        }

        void Stop(){
            P1.writeDiscrete(false, modOutput, pinDir1); 
            P1.writeDiscrete(false, modOutput, pinDir2); 
        }

        void updatePulse(){
            bool currentState = P1.readDiscrete(modInput, pinEncoder);
            if (currentState && !prevState){
                pulseCount += dir;
            }
            prevState = currentState;
        }

        void ZeroPulse(){
            pulseCount = 0;
        }

        int GetPulseCount(){
            return pulseCount;
        }

        void Home(){ 
            while (!P1.readDiscrete(modInput, pinLimitSwitch)){
                moveDir1(); 
            }
            Stop(); 
            ZeroPulse();
        }

        bool MoveTo(int targetPos){
            updatePulse();
            Serial.println(pulseCount);
            if (pulseCount < targetPos){ 
                moveDir2();
            }
            else if (pulseCount > targetPos ){
                moveDir1();
            }
            else {
                Stop();
                return true; 
            }
            return false;
        }

};