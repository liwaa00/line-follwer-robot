#define S1 12
#define S2 7
#define S3 4
#define S4 3
#define S5 2

#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11
#define ENA 5   
#define ENB 6  

int fastSpeed = 160;   
int midSpeed = 152;   

int slowSpeed = 140;
int turnSpeed  = 160;   
int balanceOffset = 4; 

int lastMove = 0; // 0=أمام ، 1=يمين ، 2=يسار

// kesilmeyi takip etme
unsigned long lostStart = 0;
bool isLost = false;

// =============================
void setup() {
  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);
  pinMode(S5, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);


  setSpeed(midSpeed); // başlanıç hızı
}

void loop() {
  int s1 = digitalRead(S1);
  int s2 = digitalRead(S2);
  int s3 = digitalRead(S3);
  int s4 = digitalRead(S4);
  int s5 = digitalRead(S5);

  bool allWhite = (s1 == 1 && s2 == 1 && s3 == 1 && s4 == 1 && s5 == 1);

  if (!allWhite) {
    isLost = false;
    lostStart = 0;


  //------------------------------------------------------------
    // T OR (+)
    if (s1 == 0 && s2 == 0 && s3 == 0 && s4 == 0 && s5 == 0) {
      setSpeed(midSpeed);
      forward(); 
      delay(200);

      int s_check = digitalRead(S3); 
      if (s_check == 1) // 5i yandıktan sonra hattın kesilmesi T
      { 
        stopMotors();
        return; 
      }
      else {
        //  (ortadaki siyah kalırsa +)
        setSpeed(midSpeed);
        forward();
        lastMove = 0;
      }
    } 
 //------------------------------------------------------------



//---DELAY (100)KONTROL ET
    //-------------------------------------------------------
    // 90 derece
    else if (s1 == 0 ) {
      setSpeed(turnSpeed);
      while (digitalRead(S3) == 1) { // ortadaki siyah olana kadar dön
        turnRight();
      }
      forward();
      delay(100);
      lastMove = 1;
    }
    else if ( (s1==0 && s2==0) ) {
      setSpeed(turnSpeed);
      while (digitalRead(S3) == 1) {
        turnRight();
      }
      forward();
      delay(100);
      lastMove = 1;
    }
     else if ( s1 == 0 && s2 == 0 && s3 == 0  ) {
      setSpeed(turnSpeed);
      while (digitalRead(S3) == 1) {
        turnRight();
      }
      forward();
      delay(100);
      lastMove = 1;
    }

    //-------------------------------------------------------



//--------------------------------------------------
   else if (s2 == 0 && s1 == 1) {
      setSpeed(slowSpeed);
      turnRight();
      lastMove = 1;
    } 
//--------------------------------------------------    




//------------------------------------------------90derecr
    else if (s5 == 0) {
      setSpeed(turnSpeed);
      while (digitalRead(S3) == 1) {
        turnLeft();
      }
      forward();
      delay(100);
      lastMove = 2;
    }
    else if ((s5==0 && s4==0)) {
      setSpeed(turnSpeed);
      while (digitalRead(S3) == 1) {
        turnLeft();
      }
      forward();
      delay(100);
      lastMove = 2;
    }

    else if ( (  s5 == 0 && s4 == 0 && s3 == 0) ) {
      setSpeed(turnSpeed);
      while (digitalRead(S3) == 1) {
        turnLeft();
      }
      forward();
      delay(100);
      lastMove = 2;
    }
    //------------------------------------------------
    
    

  
    //------------------------------------------------
    else if (s4 == 0 && s5 == 1) {
      setSpeed(midSpeed);
      turnLeft();
      lastMove = 2;
    }
        //------------------------------------------------





    //-------------------------------- 
    else if (s3 == 0 && s2 == 1 && s4 == 1) {
      setSpeed(fastSpeed);
      forward();
      lastMove = 0;
    } 
    else if (s3 == 0 && s2 == 0 && s4 == 0) {
      setSpeed(fastSpeed);
      forward();
      lastMove = 0;
    } 
  //-------------------------------------
  }
  
   else {
    // انقطاع كامل 
    if (!isLost) {
      isLost = true;
      lostStart = millis();
    }

    if (millis() - lostStart < 1500) { 
       setSpeed(fastSpeed);
       forward();
    } 
    else {
      stopMotors();
    }
  }
}

void setSpeed(int spd) {
  analogWrite(ENA, constrain(spd - balanceOffset, 0, 255));
  analogWrite(ENB, constrain(spd, 0, 255));
}  
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}