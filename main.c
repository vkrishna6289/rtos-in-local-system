#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

/* -------- Pin Definitions -------- */
#define DHTPIN 16
#define DHTTYPE DHT22
#define MQ4_PIN 2

/* -------- Sensor Objects -------- */
DHT dht(DHTPIN, DHTTYPE);
Adafruit_MPU6050 mpu;

/* -------- Task Handles -------- */
TaskHandle_t dhtTaskHandle;
TaskHandle_t mpuTaskHandle;
TaskHandle_t gasTaskHandle;


// DHT22 Task 
void DHT_Task(void *pvParameters)
{
  while(1)
  {
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" C  Humidity: ");
    Serial.println(humidity);

    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }
}


// MPU6050 Task 
void MPU_Task(void *pvParameters)
{
  sensors_event_t a, g, temp;

  while(1)
  {
    mpu.getEvent(&a, &g, &temp);

    Serial.print("Accel X: ");
    Serial.print(a.acceleration.x);
    Serial.print("  Y: ");
    Serial.print(a.acceleration.y);
    Serial.print("  Z: ");
    Serial.println(a.acceleration.z);

    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}


// MQ4 Gas Sensor Task 
void GAS_Task(void *pvParameters)
{
  while(1)
  {
    int gasValue = analogRead(MQ4_PIN);

    Serial.print("Gas Level: ");
    Serial.println(gasValue);

    vTaskDelay(1500 / portTICK_PERIOD_MS);
  }
}


void setup()
{
  Serial.begin(115200);

  /* Sensor initialization */
  dht.begin();

  if (!mpu.begin())
  {
    Serial.println("MPU6050 not detected!");
    while (1);
  }

  pinMode(MQ4_PIN, INPUT);

  //Create RTOS Tasks

  xTaskCreate(
    DHT_Task,
    "DHT Task",
    2048,
    NULL,
    1,
    &dhtTaskHandle
  );

  xTaskCreate(
    MPU_Task,
    "MPU Task",
    2048,
    NULL,
    1,
    &mpuTaskHandle
  );

  xTaskCreate(
    GAS_Task,
    "Gas Task",
    2048,
    NULL,
    1,
    &gasTaskHandle
  );
}

void loop()
{
  
}
