int x=0;
int D=0;
void setup() {
  Serial.begin(9600);
  begin();
  start();
  SLA_W();
  reg_addr_write(0x6B);
  data_write(0x00);


}

void loop() {
  re_start();
  SLA_W();
  reg_addr_write(0x3B);
  re_start();
  SLA_R();
  data_receival();
  stop();
}
void begin(){
  PRR &= B01111111;
}
void start(){
  TWCR = (1<<TWINT)|(1<<TWSTA)| (1<<TWEN);
  while (!(TWCR & (1<<TWINT))){}
  if (((TWSR & 0xF8) != 0x10)&&((TWSR & 0xF8) != 0x08)){Serial.println("Error in start");x=TWSR & 0xF8;Serial.print(x);}else{//Serial.print("Start pass : ");x=TWSR & 0xF8;Serial.println(x);
  }
}

void SLA_W(){
  TWDR = 0xD0 ;
  TWCR = (1<<TWINT) | (1<<TWEN);
  while (!(TWCR & (1<<TWINT))){//Serial.println("******");
  }
  if ((TWSR & 0xF8) != 0x18){Serial.print("Error in SLA_W = ");x=TWSR & 0xF8;Serial.println(x);}else{//Serial.print("SLA_W is passed : ");x=TWSR & 0xF8;Serial.println(x);
  }
}

void reg_addr_write(int addr){
    TWDR = addr;//0x6B;
  TWCR =  (1<<TWINT)|(1<<TWEN);
  while (!(TWCR & (1<<TWINT))){//Serial.println("******");
  }

  if ((TWSR & 0xF8)!= 0x28){Serial.print("Error in reg_addr write = ");x=TWSR & 0xF8;Serial.println(x);}else{//Serial.print("reg_addr write pass : ");x=TWSR & 0xF8;Serial.println(x);
  }
}

void data_write(int data){
   TWDR = data;//0x00;
  TWCR =  (1<<TWINT)|(1<<TWEN);
  while (!(TWCR & (1<<TWINT))){//Serial.println("******");
  }
  if ((TWSR & 0xF8)!= 0x28){Serial.print("Error in data write = ");x=TWSR & 0xF8;Serial.println(x);}else{//Serial.print("data write pass : ");x=TWSR & 0xF8;Serial.println(x);
  }
}

void re_start(){
   TWCR = (1<<TWINT)|(1<<TWSTA)| (1<<TWEN);
  while (!(TWCR & (1<<TWINT))){//Serial.println("******");
  }
  if (((TWSR & 0xF8) != 0x10)&&((TWSR & 0xF8) != 0x08)){Serial.println("Error in re-start");x=TWSR & 0xF8;Serial.print(x);}else{//Serial.print("Re-start pass : ");x=TWSR & 0xF8;Serial.println(x);
  }
}

void SLA_R(){
    TWDR = 0xD1 ;
  TWCR = (1<<TWINT) | (1<<TWEN);
  while (!(TWCR & (1<<TWINT))){//Serial.println("******");
  }
  if ((TWSR & 0xF8) != 0x40){Serial.print("Error in SLA_R = ");x=TWSR & 0xF8;Serial.println(x);}else{//Serial.print("SLA_R is passed : ");x=TWSR & 0xF8;Serial.println(x);
  }
}

void data_receival(){
  TWCR = (1<<TWINT) | (1<<TWEN)|(0<<TWEA);
  while (!(TWCR & (1<<TWINT))){//Serial.println("******");
  }
  if (((TWSR & 0xF8) != 0x50)&&((TWSR & 0xF8) != 0x058)){Serial.println("Error in data receival");x=TWSR & 0xF8;Serial.print(x);}else{//Serial.print("Data receival pass : ");x=TWSR & 0xF8;Serial.println(x);
  D=TWDR;Serial.print("D : ");Serial.println(D);
  }
}

void stop(){
  TWCR = (1<<TWINT)|(1<<TWSTO)| (1<<TWEN);
}

