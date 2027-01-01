 const int analogInPin = 13;   // Analog input pin that the EMG sensor is attached to
const int analogOutPin = 12;  // Analog output pin that the LED is attached to
const int motorInput1 = 27;   // IN1 on L298N motor driver
const int motorInput2 = 26;   // IN2 on L298N motor driver
//const int motorEnable = 25;   // ENA pin (PWM for speed control)

// Set up EMG baseline
int max_analog_dta      = 300;              // max analog data
int min_analog_dta      = 100;              // min analog data
int static_analog_dta   = 0;                // static analog data

// Function for getting EMG analog value
int getAnalog(int pin)
{
    long sum = 0;

    for(int i=0; i<8; i++)   // fewer samples averaged = faster response to a pulse
    {
        //Definition x = x + y
        sum += analogRead(pin);
    }
    //Definition variable >> number_of_bits;
    int dta = sum >> 3; // Equal to sum/(2^3)

    max_analog_dta = dta>max_analog_dta ? dta : max_analog_dta;         // if max data
    min_analog_dta = min_analog_dta>dta ? dta : min_analog_dta;         // if min data

    return dta;
}

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(115200);

  // Set motor control pins as output
  pinMode(motorInput1, OUTPUT);
  pinMode(motorInput2, OUTPUT);
  //pinMode(motorEnable, OUTPUT);

  // Set motor to OFF initially
  digitalWrite(motorInput1, LOW);
  digitalWrite(motorInput2, LOW);
  //analogWrite(motorEnable, 0);  // No speed, motor off

  // EMG base line set up
  long sum = 0;
    for(int i=0; i<1000; i++)
    {

        sum += getAnalog(analogInPin);
        delay(1);

    }

    sum /= 1000;                      //define sum = sum/1000  1000 is value of duration/ points

    static_analog_dta = sum;
    Serial.print("static_analog_dta = ");
    Serial.println(static_analog_dta);
}

void loop() {
  // Read the EMG sensor value
  int EMGvalue = getAnalog(analogInPin);                    // get Analog value
  Serial.print("EMG = ");
  Serial.print(EMGvalue);
  int Threshold = static_analog_dta + 12;     // lower offset = easier/lighter contraction triggers motion
  Serial.print("   Thr = ");
  Serial.println(Threshold);
  // Check if EMG value exceeds the threshold
  if (EMGvalue>Threshold) {
    // If EMG signal is strong, turn motor ON
    digitalWrite(motorInput1, HIGH);  // Motor rotates in one direction
    digitalWrite(motorInput2, LOW);   // Reverse is LOW
    //analogWrite(motorEnable, 255); // Full speed
  } else {
    // If EMG signal is weak, turn motor OFF
    digitalWrite(motorInput1, LOW);
    digitalWrite(motorInput2, LOW);
    //analogWrite(motorEnable, 0);  // No speed, motor off
  }

  // Delay for stability (adjust as needed)
  delay(10);   // shorter loop delay = quicker reaction to pulses
}
