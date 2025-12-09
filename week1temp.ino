// #include <Audio.h>
// #include <Wire.h>
// #include <SPI.h>
// #include <SD.h>
// #include <SerialFlash.h>

// // GUItool: begin automatically generated code
// AudioInputI2S i2s1; //xy=211,310
// AudioEffectBitcrusher bitcrusher1; //xy=476,230
// AudioMixer4 mixer1; //xy=712,309
// AudioOutputI2S i2s2; //xy=886,373
// AudioConnection patchCord1(i2s1, 0, bitcrusher1, 0);
// AudioConnection patchCord2(i2s1, 0, mixer1, 1);
// AudioConnection patchCord3(bitcrusher1, 0, mixer1, 0);
// AudioConnection patchCord4(mixer1, 0, i2s2, 0);
// AudioConnection patchCord5(mixer1, 0, i2s2, 1);
// AudioControlSGTL5000 sgtl5000_1; //xy=412,501
// // GUItool: end automatically generated code


// int bitcrusherPotPin = A17;
// int bitcrushingAmount = 0;

// void setup() {
// // put your setup code here, to run once:
// AudioMemory(12);
// sgtl5000_1.enable();
// sgtl5000_1.volume(0.5);
// sgtl5000_1.inputSelect(AUDIO_INPUT_LINEIN);
// Serial.begin(9600);
// }

// void loop() {
// int mixPotVal = analogRead(A16);
// float mixVal = mixPotVal / 1023.0;
// mixer1.gain(0, mixVal);
// mixer1.gain(1, 1.0 - mixVal);
// Serial.println(mixVal);

// bitcrushingAmount = map(analogRead(bitcrusherPotPin), 0, 1023, 1, 16);
// bitcrusher1.bits(bitcrushingAmount);
// delay(10);
// }
