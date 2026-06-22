# IoT BLE Sensor

**ESP32 기반 블루투스 LE 센서 디바이스 — IoT통신시스템 프로젝트**

## 개요
ESP32 마이크로컨트롤러를 활용한 BLE(Bluetooth Low Energy) 센서 디바이스 구현. BLE 프로토콜을 통해 센서 데이터를 무선으로 전송하는 IoT 엔드 디바이스.

## 기술 스택
- 언어: **Arduino (C++ / C)**
- 하드웨어: ESP32 (WiFi + BLE)
- 프로토콜: **BLE (Bluetooth Low Energy)** — GATT Profile
- 개발환경: Arduino IDE / PlatformIO

## 주요 기능
- BLE GATT 서비스/캐릭터리스틱 구현
- 센서 데이터 수집 및 BLE 광고(Advertising) 패킷 전송
- 저전력 모드 설계 (BLE 특성 활용)
- ESP32 내장 ADC/GPIO를 통한 센서 인터페이싱

## 폴더 구조
- `BLESensor.ino` — ESP32 BLE 센서 메인 코드

## 실행 방법
```bash
# Arduino IDE에서 BLESensor.ino 열기
# 보드: ESP32 Dev Module
# USB 연결 후 업로드
# 시리얼 모니터(115200 baud)로 BLE 광고 상태 확인
```

## 하드웨어 구성
- ESP32 DevKit V1 (또는 유사 보드)
- BLE 안테나 내장
- 센서 모듈 (온도/습도/거리 등 — 프로젝트에 따라 가변)

## 배운 점 / 강조점
- BLE 프로토콜 스택 이해 (GAP, GATT, Advertising, Service/Characteristic)
- ESP32 아키텍처 및 IDF/Arduino 프레임워크 이해
- 저전력 IoT 디바이스 설계 기초
- 임베디드 C/C++ 크로스 컴파일 환경 경험
- 시리얼 통신(UART)을 통한 디버깅 및 모니터링
