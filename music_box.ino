#include "SoftwareSerial.h"
SoftwareSerial mySerial(10, 11);
# define Start_Byte 0x7E
# define Version_Byte 0xFF
# define Command_Length 0x06
# define End_Byte 0xEF
# define Acknowledge 0x00 //Returns info with command 0x41 [0x01: info, 0x00: no info]

# define ACTIVATED LOW
# define PI 3.1415926535897932384626433832795

int buttonNext = 2;
int buttonPause = 3;
int buttonPrevious = 4;
int volumeUP = 5;
int volumeDOWN = 6;

int volume = 0;
float weelRadius = 31;
float weelPerimeter = 2 * PI  * weelRadius;
boolean isPlaying = false;


int buttonS0 = 7;
int buttonS1 = 8;

boolean last_s0 = false;
boolean last_s1 = false;
boolean current_s0 = false;
boolean current_s1 = false;

boolean forward_positions[] = {false, false, false, false};
boolean backward_positions[] = {false, false, false, false};

int forward_circle = 0;
int backward_circle = 0;

unsigned long forwardPreviousMillis = 0;
unsigned long backwardPreviousMillis = 0;
unsigned long musicEndTime = 0;  // millis();


void setup () {

  pinMode(buttonPause, INPUT_PULLUP);
  pinMode(buttonNext, INPUT_PULLUP);
  pinMode(buttonPrevious, INPUT_PULLUP);
  pinMode(volumeUP, INPUT_PULLUP);
  pinMode(volumeDOWN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(buttonS0, INPUT_PULLUP);
  pinMode(buttonS1, INPUT_PULLUP);

  mySerial.begin (9600);
  delay(1000);
  // playFirst();
  isPlaying = false;
  
}


void loop () {
  if (musicEndTime < millis()) {
    set_state(false);
    isPlaying = false;
  } else {
    set_state(true);
    isPlaying = true;
  }

  if (isPlaying) {
    digitalWrite(LED_BUILTIN, HIGH);
  } else {
    digitalWrite(LED_BUILTIN, LOW);
  }

  last_s0 = current_s0;
  last_s1 = current_s1;

  current_s0 = !digitalRead(buttonS0);
  current_s1 = !digitalRead(buttonS1);

  check_positions();

  
//  delay(10);
}

void light() {
  if (millis() - musicEndTime >= 0) {
    digitalWrite(LED_BUILTIN, LOW);
  } else {
    digitalWrite(LED_BUILTIN, HIGH);
  }
}


void check_positions() {
  // # forwards:
  if (last_s0 == false and current_s0 == true and last_s1 == false and current_s1 == false) {
    forward_positions[0]=true;
  }
  if (last_s0 == true and current_s0 == true and last_s1 == false and current_s1 == true) {
    forward_positions[1]=true;
  }
  if (last_s0 == true and current_s0 == false and last_s1 == true and current_s1 == true) {
    forward_positions[2]=true;
  }
  if (last_s0 == false and current_s0 == false and last_s1 == true and current_s1 == false) {
    forward_positions[3]=true;
  }

  // # backwards:
  if (last_s0 == false and current_s0 == false and last_s1 == false and current_s1 == true) {
    backward_positions[0]=true;
  }
  if (last_s0 == false and current_s0 == true and last_s1 == true and current_s1 == true) {
    backward_positions[1]=true;
  }
  if (last_s0 == true and current_s0 == true and last_s1 == true and current_s1 == false) {
    backward_positions[2]=true;
  }
  if (last_s0 == true and current_s0 == false and last_s1 == false and current_s1 == false) {
    backward_positions[3]=true;
  }


  if (forward_positions[0]==true and forward_positions[1]==true and forward_positions[2]==true and forward_positions[3]==true) {
    forward_circle += 1;
    forwardPreviousMillis = millis();
    forward_positions[0] = false;
    forward_positions[1] = false;
    forward_positions[2] = false;
    forward_positions[3] = false;
    if (forward_circle >= 2) {
      musicEndTime = millis()+10000;
    }
  }
  if (backward_positions[0]==true and backward_positions[1]==true and backward_positions[2]==true and backward_positions[3]==true) {
    backward_circle += 1;
    backwardPreviousMillis = millis();
    backward_positions[0] = false;
    backward_positions[1] = false;
    backward_positions[2] = false;
    backward_positions[3] = false;
    if (backward_circle >= 2) {
      musicEndTime = millis()+10000;
    }
  }

}


void checkMusicButtons() {
  if (digitalRead(buttonPause) == ACTIVATED)
  {
    if (isPlaying)
    {
      pause1();
      isPlaying = false;
    } else
    {
      isPlaying = true;
      play();
    }
  }


  if (digitalRead(buttonNext) == ACTIVATED)
  {
    if (isPlaying)
    {
      playNext();
    }
  }

  if (digitalRead(buttonPrevious) == ACTIVATED)
  {
    if (isPlaying)
    {
      playPrevious();
    }
  }

  if (digitalRead(volumeUP) == ACTIVATED)
  {
    volumeINC();
  }
  if (digitalRead(volumeDOWN) == ACTIVATED)
  {
    volumeDEC();
  }
}


void playFirst()
{
  execute_CMD(0x3F, 0, 0);
  delay(500);
  execute_CMD(0x06, 0, volume);
  delay(500);
  execute_CMD(0x11, 0, 1);
  delay(500);
}


void pause1()
{
  execute_CMD(0x0E, 0, 0);
  delay(500);
}

void play()
{
  execute_CMD(0x0D, 0, 1);
  delay(500);
}

void playNext()
{
  execute_CMD(0x01, 0, 1);
  delay(500);
}

void playPrevious()
{
  execute_CMD(0x02, 0, 1);
  delay(500);
}

void volumeINC()
{
  volume = volume + 1;
  if (volume == 31)
  {
    volume = 30;
  }
  execute_CMD(0x06, 0, volume);
  delay(500);
}
void volumeDEC()
{
  volume = volume - 1;
  if (volume == -1)
  {
    volume = 0;
  }
  execute_CMD(0x06, 0, volume);
  delay(500);
}

void set_state(bool b)
{
  if (b == true and isPlaying == false)
    {
      // pause1();
      play();
      // isPlaying = false;
    } 
    else if (b == false and isPlaying == true)
    {
      // isPlaying = true;
      // play();
      pause1();
    }
}

void execute_CMD(byte CMD, byte Par1, byte Par2)
// Excecute the command and parameters
{
  // Calculate the checksum (2 bytes)
  word checksum = -(Version_Byte + Command_Length + CMD + Acknowledge + Par1 + Par2);
  // Build the command line
  byte Command_line[10] = { Start_Byte, Version_Byte, Command_Length, CMD, Acknowledge,
                            Par1, Par2, highByte(checksum), lowByte(checksum), End_Byte
                          };
  //Send the command line to the module
  for (byte k = 0; k < 10; k++)
  {
    mySerial.write( Command_line[k]);
  }
}
