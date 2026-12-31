void setup() {

  Serial.begin(115200);
  
  DDRB |= (1 << DDB5);
  DDRB &=~ (1 << DDB3);
  PORTB |= (1 << PORTB3);

}

void loop() {
  
  Serial.println((PINB & (1 << PINB3) ? 1 : 0));
  if(!(PINB & (1 << PINB3))){
  PORTB |= (1 << PORTB5);
  }
  else{
  PORTB &=~ (1 << PORTB5);
  }
}
