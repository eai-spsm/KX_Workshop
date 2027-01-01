#define LED 2
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(LED, OUTPUT);
}

// the loop function runs over and over again forever
void loop() {
  digitalWrite(LED, HIGH);  // change state of the LED by setting the pin to the HIGH voltage level
  delay(500);                      // wait for a second
  digitalWrite(LED, LOW);   // change state of the LED by setting the pin to the LOW voltage level
  delay(1000);

  digitalWrite(LED, HIGH);  // change state of the LED by setting the pin to the HIGH voltage level
  delay(2000);                      // wait for a second
  digitalWrite(LED, LOW);   // change state of the LED by setting the pin to the LOW voltage level
  delay(500);  
  digitalWrite(LED, HIGH);  // change state of the LED by setting the pin to the HIGH voltage level
  delay(2000);                      // wait for a second
  digitalWrite(LED, LOW);   // change state of the LED by setting the pin to the LOW voltage level
  delay(1000); 

  digitalWrite(LED, HIGH);  // change state of the LED by setting the pin to the HIGH voltage level
  delay(2000);                      // wait for a second
  digitalWrite(LED, LOW);   // change state of the LED by setting the pin to the LOW voltage level
  delay(500);  
  digitalWrite(LED, HIGH);  // change state of the LED by setting the pin to the HIGH voltage level
  delay(2000);                      // wait for a second
  digitalWrite(LED, LOW);   // change state of the LED by setting the pin to the LOW voltage level
  delay(500);           // wait for a second
  digitalWrite(LED, HIGH);  // change state of the LED by setting the pin to the HIGH voltage level
  delay(500);                      // wait for a second
  digitalWrite(LED, LOW);   // change state of the LED by setting the pin to the LOW voltage level
  delay(500);
}
