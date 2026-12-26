//set up global variables and introduce libraries
const int numButtons = 5; //amount of buttons in 1a
const int buttonPins[numButtons] = {1,2,3,4,5}; //five random pins for now this is demo code
int previousState[numButtons] = {1,1,1,1,1}; //creating a default state for the
// create an array for the keyboard? just checked this is the method, allows us to read and set pins all at the same time instead of variable by variable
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
  int currentState[numButtons] = {0}; // had to declare before the loop i originally had it in because it wan't compiling without initilaizing and i dont know a work around for that
  for (int i = 0; i < numButtons; i++) {
  currentState[i] = digitalRead(buttonPins[i]);
  if (currentState[i] == 0 && previousState[i] == 1) {
Serial.println(currentState[i]); 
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

