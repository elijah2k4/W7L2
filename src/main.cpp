#include <Arduino.h>
#include <P1AM.h>
#include <WarehouseEncoder.h>


// modules
int modInput = 1;
int modOutput = 2; 
int modAnalog = 3; 

// Inputs
int rSwitchButtonHoriz = 1;
int insideLB = 2;
int outsideLB = 3; 
int rSwitchButtonVert = 4; 
int encoderHoriz = 6; 
int encoderVert = 8; 
int rSwitchButtonArmFront = 9;
int rSwitchButtonArmBack = 10;
int inRobotArm = 11;

// Outputs
int conveyorForward = 1; 
int conveyorBackward = 2; 
int motorHLeft = 3; 
int motorHRight = 4; 
int motorVDown = 5; 
int motorVUp = 6; 
int motorCForwards = 7; 
int motorCBackwards = 8; 
int outRobotArm = 13; 

// position variables
int HPos1 = 575;
int HPos2 = 1035; 
int HPos3 = 1485;
int VPos1 = 710;
int VPos2 = 560;
int VPos3 = 300; 
int VGrab1 = 570; 
int VGrab2 = 420; 
int VGrab3 = 180; 
int HRet = 10;
int VRet1 = 380;
int VRet2 = 215;


char color = 'c';
int PrevState;


// ending in 0 is getting the block holder 
// ending in 1 is putting the block in a spot 
enum MachineStates {
Pos10,
Grab10,
Return10,
Pos11,
Grab11,
Return11,
Pos20,
Grab20,
Return20,
Pos21,
Grab21,
Return21, 
Pos30,
Grab30,
Return30,
Pos31,
Grab31,
Return31,
Pos40,
Grab40,
Return40,
Pos41,
Grab41,
Return41, 
Pos50,
Grab50,
Return50,
Pos51,
Grab51,
Return51,
Pos60,
Grab60,
Return60,
Pos61,
Grab61,
Return61,
Pos70,
Grab70,
Return70, 
Pos71,
Grab71,
Return71,
Pos80,
Grab80,
Return80,
Pos81,
Grab81,
Return81,
Pos90,
Grab90,
Return90,
Pos91,
Grab91,
Return91,
  Home
  };

  // change states to basically grab 0-8 regardless of color position, names pos11 to put it pos10 to grab it 


MachineStates currentState = Home; 

// MotorEncoder(int mInput, int mOutput, int pDir1, int pDir2, int pE, int sw)

WarehouseEncoder HorizontalMove(modInput, modOutput, motorHRight, motorHLeft, encoderHoriz, rSwitchButtonHoriz);
WarehouseEncoder VerticalMove(modInput, modOutput, motorVUp, motorVDown, encoderVert, rSwitchButtonVert);


void setup() {
  delay(1000); 
  Serial.begin(115200);
  delay(1000); 

  while(!P1.init()){
    Serial.print("Waiting for connection...");
  }

}

void ConveyorForward(bool c){ // goes towards the big gantry
  P1.writeDiscrete(c, modOutput, conveyorForward);
}

void ConveyorBackward(bool c){ // away from gantry
  P1.writeDiscrete(c, modOutput, conveyorBackward);
}

bool ReadInsideConveyor(){
  return !P1.readDiscrete(modInput, insideLB);
}

bool ReadOutsideConveyor(){
  return !P1.readDiscrete(modInput, outsideLB);
}

void CantileverForwards(){
  P1.writeDiscrete(true, modOutput, motorCForwards);
  delay(3000);
  P1.writeDiscrete(false, modOutput, motorCForwards);
}

void CantileverBackwards(){
  P1.writeDiscrete(true, modOutput, motorCBackwards);
  delay(3000);
  P1.writeDiscrete(false, modOutput, motorCBackwards);
}

bool ReadHHome(){
  return !P1.readDiscrete(modInput, rSwitchButtonHoriz);
  // returns 1 if not pressed, 0 if pressed
}

bool ReadVHome(){
  return !P1.readDiscrete(modInput, rSwitchButtonVert);
  // returns 1 if not pressed, 0 if pressed
}



void loop() {
switch(currentState) { 
    case Home:

    HorizontalMove.Home();
    VerticalMove.Home();
    ConveyorBackward(true); 
    delay(660);
    ConveyorBackward(false);
    delay(1000);
    
    currentState = Pos10;

    break;

    case Pos10: 
    {
    bool WMove1 = HorizontalMove.MoveTo(HPos1) & VerticalMove.MoveTo(VPos1); 
      if (WMove1){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Grab10;
      }
      break; 
    }
    case Grab10: 
    {
      bool VertG1 = VerticalMove.MoveTo(VGrab1);
      if (VertG1){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Return10; 
      }
    break; 
    }
    
    case Return10: 
    {
      bool WRet1 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet2);
      if (WRet1){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet1);
        delay(500); 
        CantileverBackwards();
        currentState = Home;
      }
    break; 
    }

    case Pos20: 
    {
    bool WMove2 = HorizontalMove.MoveTo(HPos1) & VerticalMove.MoveTo(VPos2); 
      if (WMove2){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Grab20;
      }
      break; 
    }
    case Grab20: 
    {
      bool VertG2 = VerticalMove.MoveTo(VGrab2);
      if (VertG2){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Return20; 
      }
    break; 
    }
    
    case Return20: 
    {
      bool WRet2 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (WRet2){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Home;
      }
    break; 
    }
    case Pos30: 
    {
    bool WMove3 = HorizontalMove.MoveTo(HPos1) & VerticalMove.MoveTo(VPos3); 
      if (WMove3){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Grab30;
      }
      break; 
    }
    case Grab30: 
    {
      bool VertG3 = VerticalMove.MoveTo(VGrab3);
      if (VertG3){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Return30; 
      }
    break; 
    }
    
    case Return30: 
    {
      bool WRet3 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (WRet3){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Home;
      }
    break; 
    }

    case Pos11: 
    {
      bool VertG11 = VerticalMove.MoveTo(VPos1);
      if (VertG11){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab11: 
    {
    bool WMove11 = HorizontalMove.MoveTo(HPos1) & VerticalMove.MoveTo(VGrab1);
      if (WMove11){
        delay(3000);
        CantileverForwards();
        delay(500);
        currentState = Pos11; 
      }
    break; 
    }
    
    case Return11: 
    {
      bool WRet11 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet2);
      if (WRet11){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet1);
        delay(500); 
        CantileverBackwards();
        currentState = Grab11;
      }
    break; 
    }

    case Pos21: 
    {
      bool VertG21 = VerticalMove.MoveTo(VPos2);
      if (VertG21){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab21: 
    {
    bool WMove21 = HorizontalMove.MoveTo(HPos1) & VerticalMove.MoveTo(VGrab2);
      if (WMove21){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos21; 
      }
    break; 
    }
    
    case Return21: 
    {
      bool WRet21 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet2);
      if (WRet21){
        Serial.println("Here");
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet1);
        delay(500); 
        CantileverBackwards();
        currentState = Grab21;
      }
    break; 
    }

    case Pos31: 
    {
      bool VertG31 = VerticalMove.MoveTo(VPos3);
      if (VertG31){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab31: 
    {
    bool WMove31 = HorizontalMove.MoveTo(HPos1) & VerticalMove.MoveTo(VGrab3);
      if (WMove31){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos31; 
      }
    break; 
    }
    
    case Return31: 
    {
      bool WRet31 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet2);
      if (WRet31){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet1);
        delay(500); 
        CantileverBackwards();
        currentState = Grab31;
      }
    break; 
    }

    case Pos40: 
    {
      bool VertG1 = VerticalMove.MoveTo(VPos1);
      if (VertG1){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab40: 
    {
    bool BMove1 = HorizontalMove.MoveTo(HPos2) & VerticalMove.MoveTo(VGrab1);
      if (BMove1){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos11; 
      }
    break; 
    }
    
    case Return40: 
    {
      bool BRet1 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (BRet1){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab11;
      }
    break; 
    }

    case Pos50: 
    {
      bool VertG2 = VerticalMove.MoveTo(VPos2);
      if (VertG2){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab50: 
    {
    bool BMove2 = HorizontalMove.MoveTo(HPos2) & VerticalMove.MoveTo(VGrab2);
      if (BMove2){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos21; 
      }
    break; 
    }
    
    case Return50: 
    {
      bool BRet2 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (BRet2){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab21;
      }
    break; 
    }

    case Pos60: 
    {
      bool VertG3 = VerticalMove.MoveTo(VPos3);
      if (VertG3){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab60: 
    {
    bool BMove3 = HorizontalMove.MoveTo(HPos2) & VerticalMove.MoveTo(VGrab3);
      if (BMove3){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos31; 
      }
    break; 
    }
    
    case Return60: 
    {
      bool BRet3 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (BRet3){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab31;
      }
    break; 
    }

    case Pos41: 
    {
      bool VertG1 = VerticalMove.MoveTo(VPos1);
      if (VertG1){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab41: 
    {
    bool RMove1 = HorizontalMove.MoveTo(HPos3) & VerticalMove.MoveTo(VGrab1);
      if (RMove1){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos11; 
      }
    break; 
    }
    
    case Return41: 
    {
      bool RRet1 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (RRet1){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab11;
      }
    break; 
    }

    case Pos51: 
    {
      bool VertG2 = VerticalMove.MoveTo(VPos2);
      if (VertG2){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab51: 
    {
    bool RMove2 = HorizontalMove.MoveTo(HPos3) & VerticalMove.MoveTo(VGrab2);
      if (RMove2){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos21; 
      }
    break; 
    }
    
    case Return51: 
    {
      bool RRet2 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (RRet2){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab21;
      }
    break; 
    }

    case Pos61: 
    {
      bool VertG3 = VerticalMove.MoveTo(VPos3);
      if (VertG3){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab61: 
    {
    bool RMove3 = HorizontalMove.MoveTo(HPos3) & VerticalMove.MoveTo(VGrab3);
      if (RMove3){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos31; 
      }
    break; 
    }
    
    case Return61: 
    {
      bool RRet3 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (RRet3){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab31;
      }
    break; 
    }
        case Pos70: 
    {
      bool VertG1 = VerticalMove.MoveTo(VPos1);
      if (VertG1){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab70: 
    {
    bool BMove1 = HorizontalMove.MoveTo(HPos2) & VerticalMove.MoveTo(VGrab1);
      if (BMove1){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos11; 
      }
    break; 
    }
    
    case Return70: 
    {
      bool BRet1 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (BRet1){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab11;
      }
    break; 
    }

    case Pos80: 
    {
      bool VertG2 = VerticalMove.MoveTo(VPos2);
      if (VertG2){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab80: 
    {
    bool BMove2 = HorizontalMove.MoveTo(HPos2) & VerticalMove.MoveTo(VGrab2);
      if (BMove2){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos21; 
      }
    break; 
    }
    
    case Return80: 
    {
      bool BRet2 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (BRet2){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab21;
      }
    break; 
    }

    case Pos90: 
    {
      bool VertG3 = VerticalMove.MoveTo(VPos3);
      if (VertG3){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab90: 
    {
    bool BMove3 = HorizontalMove.MoveTo(HPos2) & VerticalMove.MoveTo(VGrab3);
      if (BMove3){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos31; 
      }
    break; 
    }
    
    case Return90: 
    {
      bool BRet3 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (BRet3){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab31;
      }
    break; 
    }

    case Pos71: 
    {
      bool VertG1 = VerticalMove.MoveTo(VPos1);
      if (VertG1){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab71: 
    {
    bool RMove1 = HorizontalMove.MoveTo(HPos3) & VerticalMove.MoveTo(VGrab1);
      if (RMove1){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos11; 
      }
    break; 
    }
    
    case Return71: 
    {
      bool RRet1 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (RRet1){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab11;
      }
    break; 
    }

    case Pos81: 
    {
      bool VertG2 = VerticalMove.MoveTo(VPos2);
      if (VertG2){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab81: 
    {
    bool RMove2 = HorizontalMove.MoveTo(HPos3) & VerticalMove.MoveTo(VGrab2);
      if (RMove2){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos21; 
      }
    break; 
    }
    
    case Return81: 
    {
      bool RRet2 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (RRet2){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab21;
      }
    break; 
    }

    case Pos91: 
    {
      bool VertG3 = VerticalMove.MoveTo(VPos3);
      if (VertG3){
        delay(500);
        CantileverBackwards();
        delay(500);
        currentState = Home;
      }
      break; 
    }
    case Grab91: 
    {
    bool RMove3 = HorizontalMove.MoveTo(HPos3) & VerticalMove.MoveTo(VGrab3);
      if (RMove3){
        delay(500);
        CantileverForwards();
        delay(500);
        currentState = Pos31; 
      }
    break; 
    }
    
    case Return91: 
    {
      bool RRet3 = HorizontalMove.MoveTo(HRet) & VerticalMove.MoveTo(VRet1);
      if (RRet3){
        delay(500);
        CantileverForwards();
        delay(500);
        VerticalMove.MoveTo(VRet2);
        delay(500); 
        CantileverBackwards();
        currentState = Grab31;
      }
    break; 
  }
}
}