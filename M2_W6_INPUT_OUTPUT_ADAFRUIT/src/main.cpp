#include <Arduino.h>

#include "config.h"

#define SEND_INTERVAL_MILLIS 10000

unsigned long lastSentTime = 0;

AdafruitIO_Feed *sensorFeed = io.feed("cloud-datalogger.cloud-datalogger-sensor");
AdafruitIO_Feed *actuatorFeed = io.feed("cloud-datalogger.cloud-datalogger-actuator");

void sendRandomMessage()
{
  float val = random(10000) / 100.0;
  Serial.print("sending -> ");
  Serial.println(val);
  sensorFeed->save(val);
}

void handleMessage(AdafruitIO_Data *data)
{
  float val = data->toFloat();
  Serial.print("received <- ");
  Serial.println(val);
}

void setup()
{
  Serial.begin(9600);
  while (!Serial)
    ;

  Serial.print("Connecting to Adafruit IO");
  io.connect();

  actuatorFeed->onMessage(handleMessage);

  while (io.status() < AIO_CONNECTED)
  {
    Serial.print(".");
    delay(500);
  }

  Serial.println();
  Serial.println(io.statusText());
}

void loop()
{
  io.run();
  if ((millis() - lastSentTime) > SEND_INTERVAL_MILLIS)
  {
    sendRandomMessage();
    lastSentTime = millis();
  }
}

// LED
// #define LED_PIN D5

// // set up the 'digital' feed
// AdafruitIO_Feed *digital = io.feed("digital");

// // this function is called whenever an 'digital' feed message
// // is received from Adafruit IO. it was attached to
// // the 'digital' feed in the setup() function above.
// void handleMessage(AdafruitIO_Data *data)
// {

//   Serial.print("received <- ");

//   if (data->toPinLevel() == HIGH)
//     Serial.println("HIGH");
//   else
//     Serial.println("LOW");

//   // write the current state to the led
//   digitalWrite(LED_PIN, data->toPinLevel());
// }

// void setup()
// {

//   // set led pin as a digital output
//   pinMode(LED_PIN, OUTPUT);

//   // start the serial connection
//   Serial.begin(9600);

//   // wait for serial monitor to open
//   while (!Serial)
//     ;

//   // connect to io.adafruit.com
//   Serial.print("Connecting to Adafruit IO");
//   io.connect();

//   // set up a message handler for the 'digital' feed.
//   // the handleMessage function (defined below)
//   // will be called whenever a message is
//   // received from adafruit io.
//   digital->onMessage(handleMessage);

//   // wait for a connection
//   while (io.status() < AIO_CONNECTED)
//   {
//     Serial.print(".");
//     delay(500);
//   }

//   // we are connected
//   Serial.println();
//   Serial.println(io.statusText());

//   digital->get();
// }

// void loop()
// {
//   // io.run(); is required for all sketches.
//   // it should always be present at the top of your loop
//   // function. it keeps the client connected to
//   // io.adafruit.com, and processes any incoming data.
//   io.run();
// }