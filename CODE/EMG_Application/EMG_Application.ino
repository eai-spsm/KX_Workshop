const int analogInPin = 13;   // Analog input pin that the EMG sensor is attached to
const int analogOutPin = 12;  // Analog output pin that the LED is attached to


// Set up EMG baseline
int max_analog_dta      = 300;              // max analog data
int min_analog_dta      = 100;              // min analog data
int static_analog_dta   = 0;                // static analog data 

// Function for getting EMG analog value 
int getAnalog(int pin)
{
    long sum = 0;
    
    for(int i=0; i<32; i++)
    {
        //Definition x = x + y 
        sum += analogRead(pin);
    }
    //Definition variable >> number_of_bits;
    int dta = sum >> 5; // Equal to sum/(2^5)
    
    max_analog_dta = dta>max_analog_dta ? dta : max_analog_dta;         // if max data
    min_analog_dta = min_analog_dta>dta ? dta : min_analog_dta;         // if min data
    
    return dta;
}

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(115200);
  
  
  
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
  int Threshold = static_analog_dta + 30;     //+30 To shift from baseline and activate action  
  Serial.print("   Thr = ");
  Serial.println(Threshold);
  // Check if EMG value exceeds the threshold
  

  // Delay for stability (adjust as needed)
  delay(100);
}