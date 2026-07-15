#include <Servo.h>

Servo servo;

// Ultrasonic Sensor Pins
const int trigPin = 9;
const int echoPin = 10;

// L293D Motor Driver Pins
const int IN1 = 7;
const int IN2 = 8;
const int IN3 = 2;
const int IN4 = 4;

const int ENA = 5;
const int ENB = 6;

long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  analogWrite(ENA, 250);  
  analogWrite(ENB, 115);
 
  servo.attach(3);
  servo.write(90);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);
}

void loop()
{
    servo.write(90);          // Always look forward
    delay(150);

    distance = getDistance();

    Serial.print("Front: ");
    Serial.println(distance);

    if(distance == -1 || distance > 25)
    {
        forward();
    }
    else
    {
        stopRobot();
        delay(100);

        backward();
        delay(300);

        stopRobot();
        delay(100);

        // Look Left
        servo.write(0);
        delay(700);
        int leftDistance = getDistance();

        // Look Right
        servo.write(180);
        delay(700);
        int rightDistance = getDistance();

        // Return to Front
        servo.write(90);
        delay(300);

        Serial.print("Left = ");
        Serial.println(leftDistance);

        Serial.print("Right = ");
        Serial.println(rightDistance);

        if(leftDistance > rightDistance)
        {
            left();
            delay(600);
        }
        else
        {
            right();
            delay(600);
        }

        stopRobot();
        delay(100);
    }
}

void forward()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward()
{
   digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

}

void left()
{
   digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

   digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right()
{
 digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

    digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot()
{

   digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

}

int getDistance()
{
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

     duration = pulseIn(echoPin, HIGH);

      Serial.print("Duration = ");
      Serial.println(duration);

    if (duration == 0)
    {
        return -1;
    }

   
    return duration * 0.034 / 2;
}