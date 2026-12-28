//set up global variables and introduce libraries
const int numButtons = 12; //amount of buttons in one octave
const int buttonPins[numButtons] = {33,34,35,36,37,32,31,30,29,28,27,26}; // 12 pins now, I'll have tochange 27 and 26 because they are analog
int previousState[numButtons] = {1,1,1,1,1,1,1,1,1,1,1,1}; //creating a default state for the
// creat an array assigning each frequency value to each button, (make sure wiring is all correct)
void setup() {
// Initialize serial communication at 9600 bits per second
  Serial.begin(9600);
// set up pin mode for which ones are inputs v outputs, include pullup resistors for buttons, make sure the frequencies are an array of floats
for (int i = 0; i < numButtons; i++) {
  pinMode(buttonPins[i], INPUT_PULLUP);
}

// I'll need to put all the audio library auto gen code here
}

void loop() {
  // put your main code here, to run repeatedly:
  int currentState[numButtons] = {0};
   
  for (int i = 0; i < numButtons; i++) {
  currentState[i] = digitalRead(buttonPins[i]); // had to declare before the loop i originally had it in because it wan't compiling without initilaizing and i dont know a work around for that
  if (currentState[i] == 0 && previousState[i] == 1) {
Serial.print("Button "); 
Serial.print(buttonPins[i]);
Serial.println(" Pressed!"); //reading out the buttons pressed
  };

previousState[i] = currentState[i]; //tried to do this outside this for function but then I got an invalid array assignment error, works in the for loop tho, had it in the if statement which led to inconsistent update
  };
  delay(20); //delay time hasnt been set yet

  //have a function read the state of the waveform button variable and generate waveform based on that
  //have a function that reads the array and since its in input pull up it anyone that is low it should read
  // need to have the button that is pressed play the note that is associated with it
  // need to add buffer array for when you press a key and  then press another
  // need to have a function that willread if an octave button is pressed, then it has to adjust the array of frequencys i made, this has to go before the other functions that play a note
  //also need a function that maps the potentiometer value to the volume
// 
}

