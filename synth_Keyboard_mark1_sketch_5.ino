//set up global variables and introduce libraries
#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>

// GUItool: begin automatically generated code
AudioSynthWaveform       waveform1;      //xy=329.3333396911621,330.3333377838135
AudioOutputI2S           i2s1;           //xy=575.3333282470703,495.3333282470703
AudioEffectEnvelope      envelope1;      //xy=661.3333778381348,297.3333349227905
AudioOutputUSB           usb1;           //xy=990.3333868980408,325.3333377838135
AudioConnection          patchCord1(waveform1, envelope1);
AudioConnection          patchCord2(envelope1, 0, usb1, 0);
AudioConnection          patchCord3(envelope1, 0, usb1, 1);
// GUItool: end automatically generated code


//Audio library setup above
const int numButtons = 12; //amount of buttons in one octave
const int noteButtonPins[numButtons] = {33,34,35,36,37,32,31,30,29,28,27,26}; // 12 pins now, I'll have to change 27 and 26 because they are analog, 12/30, though about adding an analog multiplexer instead so maybe i wont have to switch, will do more research
int nCurrentState[numButtons] = {1,1,1,1,1,1,1,1,1,1,1,1};
int nPreviousState[numButtons] = {1,1,1,1,1,1,1,1,1,1,1,1}; //creating a default state for the buttons
float notes[numButtons] = {261.63, 277.18, 293.66, 311.13, 329.63, 349.23, 369.99, 392, 415.3, 440, 466.16, 493.88}; //frequencies of all the notes in the 4th octave according to https://muted.io/note-frequencies/
int octaveUp = 0;
int octaveDown = 1; //these are the pins for the octave controlling buttons
int upPreviousState = 1; //setting up previous state for up octave button
int downPreviousState = 1; //setting up previous state for down octave button
int octaveState = 0; //octave counter
int waveButton = 2; //waveform button pin
int wavePreviousState = 1; //setting up previous state for waveform button
int waveButtonCounter = 0;  //variable to count how many times the waveform button has been changed
int waveformState = 0; //intial state for waveform selection
int currentWaveform = WAVEFORM_SINE; //waveform variable
int volumePotPin = A11; // pin associated with potentiometer reading
const float divPot = 1/1023.0f; //setting up this here so we only have to do division once, then it can multiply all the times we need to map a potentiometer
int volPrevState = 0;
void setup() {
// Initialize serial communication at 9600 bits per second
  Serial.begin(9600);
for (int i = 0; i < numButtons; i++) {
  pinMode(noteButtonPins[i], INPUT_PULLUP);
 
}
 pinMode(octaveUp, INPUT_PULLUP);
 pinMode(octaveDown, INPUT_PULLUP);
 pinMode(waveButton, INPUT_PULLUP);
 pinMode(volumePotPin, INPUT);
AudioMemory(10); //im using ten for now, I'm not sure how this number should be decided
}

void loop() {
  // put your main code here, to run repeatedly:
  int volCurrentState = analogRead(volumePotPin);
  float volumeNorm = volCurrentState*divPot; //reading the volume pot and converting it to the range for waveform function
  float volume = volumeNorm*volumeNorm*volumeNorm; // this make it sound more even as you turn the volume duw to the fact we percieve sounds logarithmically
  int waveCurrentState = digitalRead(waveButton);
  
  if (waveCurrentState == 0 && wavePreviousState == 1){ //function is for changing the waveform with the waveform button
    waveButtonCounter++ ;
    waveformState = waveButtonCounter % 4;
    Serial.println(waveformState);
    if(waveformState == 0 ){
     currentWaveform = WAVEFORM_SINE; 
    }
    if(waveformState == 1 ){
    currentWaveform = WAVEFORM_SQUARE; 
    }
    if(waveformState == 2 ){
    currentWaveform = WAVEFORM_SAWTOOTH; 
    }
    if(waveformState == 3 ){
     currentWaveform = WAVEFORM_TRIANGLE; 
    }
  }
  int upCurrentState = digitalRead(octaveUp);
  int downCurrentState = digitalRead(octaveDown); //setting up the current states for the octaves
  if (upCurrentState == 0 && upPreviousState == 1 && octaveState < 3) { //function for adjusting the octave 
    for (int i = 0; i < numButtons; i++) {
      notes[i] = notes[i]*2;
    }
    octaveState++;
  }
  if (downCurrentState == 0 && downPreviousState == 1 && octaveState > -2) {
    for (int i = 0; i < numButtons; i++) {
      notes[i] = notes[i]*.5; //im using multiplication here because it runs slightly quicker, I used an uno board before which doesn't have dedicated division hardware like the teensy does but it is still slightly faster this way
    }
      octaveState--; 
  }
  for (int i = 0; i < numButtons; i++) {
  nCurrentState[i] = digitalRead(noteButtonPins[i]); // had to declare before the loop i originally had it in because it wan't compiling without initilaizing and i dont know a work around for that

  if (nCurrentState[i] == 0 && nPreviousState[i] == 1) {
Serial.print("Button "); 
Serial.print(notes[i]);
Serial.println(" Pressed!"); //reading out the buttons pressed
waveform1.begin(currentWaveform);
waveform1.frequency(notes[i]);
}
if (nCurrentState[i] == 0){
  waveform1.amplitude(volume);
  }
if (nCurrentState[i] == 1 && nPreviousState[i] == 0){
waveform1.amplitude(0);
 //tried to do this outside this for function but then I got an invalid array assignment error, works in the for loop tho, had it in the if statement which led to inconsistent update  
  }

nPreviousState[i] = nCurrentState[i];
}
upPreviousState = upCurrentState;
downPreviousState = downCurrentState; //updating the octave state buttons
wavePreviousState = waveCurrentState; //updating wave button state
volPrevState = volCurrentState; //updating volume state
  delay(10); //delay time hasnt been set yet, this is to debounce keys

  //have a function read the state of the waveform button variable and generate waveform based on that


  // need to add buffer array for when you press a key and  then press another

  //also need a function that maps the potentiometer value to the volume
// 
  }

