#include "calc.h"

const int INPUT_MAX = 80;
char input[INPUT_MAX + 1]; // +1 pro '\0'
int inputLen = 0;
EXPRESSION_ELEMENT output;

void clearInput() {
  inputLen = 0;
  input[0] = '\0';
}
const byte NUMERO = 2;
const byte OPERACAO = 3;
const byte IGUAL = 4;

void appendChar(char c) {
  if (inputLen < INPUT_MAX) {
    input[inputLen++] = c;
    input[inputLen] = '\0';
  }
}

// TECLADO

const byte ROWS = 3;
const byte COLS = 5;

byte rowPins[ROWS] = {2, 3, 4};
byte colPins[COLS] = {5, 6, 7, 8, 9};

char keys[ROWS][COLS] = {
  {'0', '1', '2', '3', '4'},
  {'5', '6', '7', '8', '9'},
  {'+', '-', '*', '/', '='}
};

char readButtonPressed() {
  for (uint8_t col = 0; col < COLS; col++) {
    digitalWrite(colPins[col], LOW);

    for (uint8_t row = 0; row < ROWS; row++) {
      if (digitalRead(rowPins[row]) == LOW) {
        digitalWrite(colPins[col], HIGH);
        return keys[row][col];
      }
    }

    digitalWrite(colPins[col], HIGH);
  }
  return 0;
}

void setup() {
    Serial.begin(9600);
    clearInput();

    for (uint8_t row = 0; row < ROWS; row++) {
      pinMode(rowPins[row], INPUT_PULLUP);
    }
    for (uint8_t col = 0; col < COLS; col++) {
      pinMode(colPins[col], OUTPUT);
      digitalWrite(colPins[col], HIGH);
    }

    Serial.println("--- teclado inicializado ---");

    // pinMode(NUMERO, INPUT_PULLUP);
    // pinMode(OPERACAO, INPUT_PULLUP);
    // pinMode(IGUAL, INPUT_PULLUP);

    // simulando a digitação da expressão
    // appendChar('9');
    // Serial.println(input);

    // simulando o pressionamento de "="
    // EXPRESSION_ELEMENT output;
    // calculate(input, &output);

    // if (IS_ERROR(output.flags)) {
    //   Serial.println("yes");
    //   Serial.println(getErrorMessage(output.content.symbol_char));
    // } else {
    //   Serial.println("no");
    //   Serial.println(getResultString(output));
    // }

    // char input[] = "1+1";
    // EXPRESSION_ELEMENT output;
    
    // // --------------------------------------------------------

    // calculate(input, &output);

    // // --------------------------------------------------------

    // outputString = IS_ERROR(output.flags)
    //     ? getErrorMessage(output.content.symbol_char)
    //     : getResultString(output);


	// Serial.begin(9600); // ?

    // if (IS_ERROR(output.flags))
    // {
    //   Serial.println(outputString);
	//   delay(3000);
	//   Serial.println(input);
    // }
	// else {
	// 	Serial.println(outputString);
	// }

    // // --------------------------------------------------------
}

void loop() {
  char key = readButtonPressed();

  if (key && key != '=') {
    appendChar(key);
    Serial.println(input);
    delay(1000);
  }

  if (key && key == '=') {
    calculate(input, &output);

    if (IS_ERROR(output.flags)) {
      Serial.println("error");
      Serial.println(getErrorMessage(output.content.symbol_char));
    } else {
      Serial.println("not error");
      Serial.println(getResultString(output));
    }

    delay(1000);
  }
}