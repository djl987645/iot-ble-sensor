#include "ArduinoBLE.h"
#include "DHT.h"

#define DHTPIN 2         // 온습도 센서 D2
#define DHTTYPE DHT11    // 온습도 센서 DHT11 모델
#define LUMINANCE_PIN A1 // 조도 센서 A1
#define SWITCH_PIN 3     // 스위치 D3

DHT dht(DHTPIN, DHTTYPE);

struct SensorData
{
    uint16_t companyId = 0xffff; // 회사 ID(Unknown)
    uint16_t deviceId = 0x1234;  // 기기 ID
    int16_t temperature;         // 온도
    int16_t humidity;            // 습도
    int16_t luminance;           // 조도
    int8_t sw;                   // 스위치
};

SensorData sensorData;

void printSensorData(struct SensorData *data) // 각 센서 정보 출력
{
    Serial.print("Temperature: ");
    Serial.print(data->temperature);
    Serial.print(" Humidity: ");
    Serial.print(data->humidity);
    Serial.print(" Luminance: ");
    Serial.print(data->luminance);
    Serial.print(" Switch: ");
    Serial.println(data->sw);
}

void setup()
{
    Serial.begin(9600); // 시리얼 Baud rate
    while (!Serial)
        ;

    dht.begin();

    pinMode(LUMINANCE_PIN, INPUT); // 조도 센서 PinMode 초기화
    pinMode(SWITCH_PIN, INPUT);    // 스위치 PinMode 초기화

    if (!BLE.begin()) // BLE 시작 및 검증
    {
        Serial.println("starting BLE failed!");
        while (1)
            ;
    }

    BLE.setConnectable(false);
    BLE.setLocalName("201811057박종민");
    BLE.setAdvertisingInterval(8000);
}

void loop()
{
    // 센서 데이터 수집
    sensorData.temperature = dht.readTemperature();
    sensorData.humidity = dht.readHumidity();
    sensorData.luminance = analogRead(LUMINANCE_PIN);
    sensorData.sw = digitalRead(SWITCH_PIN);

    // Advertising 패킷 제작
    BLEAdvertisingData advData;
    advData.setManufacturerData((uint8_t *)&sensorData, sizeof(sensorData));
    BLE.setAdvertisingData(advData);

    // Advertising 패킷 전송
    BLE.advertise();
    delay(1);
    BLE.stopAdvertise();

    // 시리얼 출력
    printSensorData(&sensorData);

    delay(1000); // 1초에 한 번씩 시리얼 출력 및 Advertising 패킷 전송
}
