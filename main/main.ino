#include "calc.h"

char* outputString;

const int INPUT_MAX = 80;
char input[INPUT_MAX + 1]; // +1 pro '\0'
int inputLen = 0;

void clearInput() {
  inputLen = 0;
  input[0] = '\0';
}

void appendChar(char c) {
  if (inputLen < INPUT_MAX) {
    input[inputLen++] = c;
    input[inputLen] = '\0';
  }
}

void setup() {
    Serial.begin(9600);
    clearInput();

    // simulando digitação
    appendChar('1');
    appendChar('+');
    appendChar('1');

    Serial.println(input);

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
	// Serial.println(outputString);
}