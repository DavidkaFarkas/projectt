#include <TM1638plus_Model2.h>
#include "TM1638plus_common.h"

#define STROBE_TM 14
#define CLOCK_TM 5
#define DIO_TM 4

bool swap_nibbles = false; //Default is false if left out, see issues section in readme at URL
bool high_freq = false; //default false, If using a high freq CPU > ~100 MHZ set to true.

 
TM1638plus_Model2 tm(STROBE_TM, CLOCK_TM, DIO_TM, swap_nibbles, high_freq);

String cinput = "";
float  operand1 = 0;
char operation = ' ';
unsigned long equalPressedTime = 0;
bool isFunctionMode = false;

const char keys[16] = {
  '7','8','9','/',
  '4','5','6','*',
  '1','2','3','-',
  '0','.','=','+'
};






void setup() {
  Serial.begin(115200);
  tm.displayBegin();
  tm.DisplayStr("HELLO");            
     
} 

void handleLongEqualPress() {
  // Hosszú nyomásra aktiváljuk a törlés módot: + gomb = CLEAR
  delay(500);
  cinput = "";
  operand1 = 0;
  operation = ' ';
  isFunctionMode = false;
  tm.DisplayStr("        ");  // teljes kijelző törlése 
  tm.DisplayStr(cinput.c_str());
  Serial.println("Törlés funkcio");
}

void handleShortEqualPress() {
  float operand2 = cinput.toInt();
  float result = calculate(operand1, operand2, operation);
  tm.DisplayStr(String(result).c_str());
  cinput = String(result);
  operation = ' ';

  isFunctionMode = !isFunctionMode; 
  Serial.println(isFunctionMode ? "Funkció mód: BE" : "Funkció mód: KI");
}

void handleClearEntry() {
  if (cinput.length() > 0) {
    cinput.remove(cinput.length() - 1); 
    if (cinput.length() == 0) {
      tm.DisplayStr("0");
    } else {
      tm.DisplayStr("        ");  
      tm.DisplayStr(cinput.c_str()); 
    }
  } else {
    tm.DisplayStr("0");
  }

 
}


void handleKey(char key) {
    if (isFunctionMode) {
    
    if (key == '+') {
      cinput = "";
      operand1 = 0;
      operation = ' ';
      tm.DisplayStr(cinput.c_str());
    } else if (key == '-') {
      
      tm.DisplayStr("MEM SAV");
 
    } else if (key == '*') {
      tm.DisplayStr("MEM RCL");
    } else if (key == '/') {
      tm.DisplayStr("MEM CLR");
    }

    delay(500);
    isFunctionMode = false;
    tm.DisplayStr("0");
    return;
  }
  Serial.println((int)key);
  //uint8_t keyIndex = key - '0'; 
  
  if (key >= '0' && key <= '9')
  {
    cinput += key;
    tm.DisplayStr(cinput.c_str());
  }else if (cinput.indexOf('.') == -1 && key == '.') {
    cinput += '.';
  }  else if (key == '/') {
    
    operand1 = cinput.toFloat();
    operation = '/';
    cinput = "";
    Serial.println("osztas_funkcio");
    
  }  else if (key == '*' ) {
    
    operand1 = cinput.toFloat();
    operation = '*';
    cinput = "";
    Serial.println("szorzas_funkcio");
  }  else if (key == '-' ) {
    
    operand1 = cinput.toFloat();
    operation = '-';
    cinput = "";
    Serial.println("kivonas_funkcio");
  }  else if (key == '+' ) {
    operand1 = cinput.toFloat();
    operation = '+';
    cinput = "";
    Serial.println("osszeadas_funkcio");
    
  }
  else if (key == '=') {
      float operand2 = cinput.toFloat();
      float result = calculate(operand1, operand2, operation);
      tm.DisplayStr(String(result).c_str());
      cinput = String(result);
      operation = ' ';
  }
}
  float calculate(float a, float b, char op) {
    switch(op) {
      case '+': return a + b;
      case '-': return a - b;
      case '*': return a * b;
      case '/': return b != 0 ? a / b : 0;
      default: return 0;
  }
}


void loop() {
  uint16_t key = tm.ReadKey16(); // leolvassuk a 16 gomb állapotát
  static bool equalWasPressed = false;
  static bool equalHandled = false;
  
  if (key > 0 && key <= 16) {
    char pressedKey =keys[key-1];
    if (pressedKey == '=') {
      if (!equalWasPressed) {
        equalPressedTime = millis();
        equalWasPressed = true;
        equalHandled = false;
      } else if (!equalHandled && millis() - equalPressedTime > 1000) {
          
          uint16_t longPressKeys = tm.ReadKey16(); //gombok ujraolvasasa
          
          bool eqStillPressed = longPressKeys & (1 << 13);
          bool plusPressed = longPressKeys & (1 << 15); //megnezem le van e nyomva a + 
          bool minusPressed = longPressKeys & (1 << 11); //megnezem le van e nyomva a -
          
          if (eqStillPressed && plusPressed) {
            handleLongEqualPress();
          }else if(eqStillPressed && minusPressed){
              handleClearEntry();
          }else {
              Serial.println("Hosszú = nyomás, de + nincs nyomva - nincs törlés");
          }

          equalHandled = true;
          }
    } else {
      handleKey(pressedKey);
      delay(500); 
    }

  } else {
    if (equalWasPressed && !equalHandled) {
      // Rövid lenyomás volt
      handleShortEqualPress();
    }
    equalWasPressed = false;
    equalHandled = false;
  }
}
  

    
      
