//set up global variables and introduce libraries
const int numButtons = 12; //amount of buttons in one octave
const int noteButtonPins[numButtons] = {33,34,35,36,37,32,31,30,29,28,27,26}; // 12 pins now, I'll have to change 27 and 26 because they are analog, 12/30, though about adding an analog multiplexer instead so maybe i wont have to switch, will do more research
int nPreviousState[numButtons] = {1,1,1,1,1,1,1,1,1,1,1,1}; //creating a default state for the buttons
float notes[numButtons] = {261.63, 277.18, 293.66, 311.13, 329.63, 349.23, 369.99, 392, 415.3, 440, 466.16, 493.88}; //frequencies of all the notes in the 4th octave according to https://muted.io/note-frequencies/
const float minNote = 65.4075; // minimum note the synth will play, needs to be adjusted later when testing out hardware to find where a good min note is
const float maxNote = 3951.04; //max note, also needs adjustment later
bool aboveMin = true;
bool belowMax = true; // setting up booleans to stop octave adjustment at limits
int octaveUp = 0;
int octaveDown = 1; //these are the pins for the octave controlling buttons
int upPreviousState = 1; //setting up previous state for up octave button
int downPreviousState = 1; //setting up previous state for down octave button
void setup() {
// Initialize serial communication at 9600 bits per second
  Serial.begin(9600);
for (int i = 0; i < numButtons; i++) {
  pinMode(noteButtonPins[i], INPUT_PULLUP);
 
}
 pinMode(octaveUp, INPUT_PULLUP);
 pinMode(octaveDown, INPUT_PULLUP);
// I'll need to put all the audio library auto gen code here
}

void loop() {
  // put your main code here, to run repeatedly:
  //this next function is going to read the array of notes to find min note and max note to set limits for octave button functions
 for(int i = 0; i < numButtons; i++) {
 if (notes[i] == minNote){
  aboveMin = false;
 }
 if (notes[i] == maxNote) {
  belowMax = false;
 }
 } //this for function is checking to make sure our notes are within our desired range
  int nCurrentState[numButtons] = {0}; //Ihad add this part because it kept saying i need to initalize the array first, I don't exactly understand why tht was an issue but declaring it outside works consistintly as a fix
  int upCurrentState = digitalRead(octaveUp);
  int downCurrentState = digitalRead(octaveDown); //setting up the current states for the octaves
  //*important!!!* adjust this function down here, its going to have to be a for statement because you cant do array multiplication straight up like this
  //also it might be worth trying to make a variable that counts how mny times the button has been pressed and changing octaves that way, it would be simple and it would be easy to input and should be just as if not more reliable
  if (upCurrentState == 0 && upPreviousState == 1 && aboveMin == true) {
    notes = notes * 2;
  }
  if (downCurrentState == 0 && downPreviousState == 1 && belowMax == true) {
    notes = notes * .5;
  }
  for (int i = 0; i < numButtons; i++) {
  nCurrentState[i] = digitalRead(noteButtonPins[i]); // had to declare before the loop i originally had it in because it wan't compiling without initilaizing and i dont know a work around for that
  if (nCurrentState[i] == 0 && nPreviousState[i] == 1) {
Serial.print("Button "); 
Serial.print(notes[i]);
Serial.println(" Pressed!"); //reading out the buttons pressed
  };

nPreviousState[i] = nCurrentState[i]; //tried to do this outside this for function but then I got an invalid array assignment error, works in the for loop tho, had it in the if statement which led to inconsistent update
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

