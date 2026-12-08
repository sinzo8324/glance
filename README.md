# Glance

Glance는 GeekMagic 기기에서 암호화폐, 원/달러 환율, 국내 주식 시세와 Raspberry Pi 상태를 표시하는 커스텀 펌웨어입니다. ESP8266용은 Glance Ultra, ESP32용은 Glance Pro입니다.

## 주요 기능

- 빗썸: BTC, ETH, KAIA, USDT, USDC 원화 시세
- Yahoo Finance: 코스피, 삼성전자, SK하이닉스, KODEX ETF, USD/KRW
- Open-Meteo: 현재 날씨
- 야간 시계, 밝기 및 화면 전환 주기 설정
- Raspberry Pi CPU, 메모리, 디스크, 온도 모니터링
- 웹 브라우저를 통한 설정 및 OTA 업데이트
- 암호화폐와 국내 시장의 미니 가격 그래프
- 터치 메뉴 조작(Pro 내장 정전식 패드 / Ultra GPIO4 TTP223)을 지원하며, Pro는 비동기 데이터 갱신을 지원합니다.

## 프로젝트 안내

이 저장소는 개인 학습을 위한 비공식·비상업적 프로젝트입니다. GeekMagic, CoinGecko 및 표시되는 암호화폐 프로젝트와 공식적인 제휴·후원·승인 관계가 없습니다.

GeekMagic을 비롯한 제품명, 회사명, 암호화폐 명칭과 로고 및 기타 상표는 각 권리자에게 귀속됩니다. 저장소에 포함된 명칭과 작은 아이콘은 호환 기기와 표시 대상을 식별하기 위해 사용됩니다.

화면용 글꼴 비트맵은 SIL Open Font License 1.1로 배포되는 Noto Sans와 Noto Sans CJK KR을 이용해 생성합니다. 생성 스크립트와 사용 글꼴 경로는 `tools/`에서 확인할 수 있습니다.

## 빌드

[PlatformIO](https://platformio.org/install)를 설치한 뒤 프로젝트 폴더에서 실행합니다.

```bash
# Glance Ultra
pio run -e esp12e

# Glance Pro
pio run -e esp32-pro
```

완성된 펌웨어는 각각 `.pio/build/esp12e/firmware.bin`과 `.pio/build/esp32-pro/firmware.bin`에 생성됩니다. 기종이 다른 펌웨어를 업로드하지 않도록 주의하세요.

## 설치

출고 펌웨어의 웹 화면에서 **Firmware Upgrade**를 열고 생성된 `firmware.bin`을 업로드합니다. 최초 설치 전에 원본 펌웨어를 백업하는 것을 권장합니다.

USB-UART로 설치하려면 대상 기기의 TX, RX, GND를 연결하고 부팅할 때 GPIO0을 GND로 내려 업로드 모드로 진입한 후 기종에 맞는 명령을 실행합니다.

```bash
# Glance Ultra
pio run -e esp12e -t upload

# Glance Pro
pio run -e esp32-pro -t upload
```

Glance Pro의 확인된 화면 및 터치 핀 정보는 `platformio.ini`에 기록되어 있습니다.

## 처음 실행

1. 기기를 켜고 휴대폰에서 기기 화면에 표시된 Wi-Fi에 연결합니다. Ultra는 `glanceUltra-195B6E`, Pro는 `glancePro-C82D94` 같은 형식이며, 끝의 6자리는 Wi-Fi MAC 주소로 정해집니다.
2. 자동으로 열린 설정 화면에서 사용할 2.4GHz Wi-Fi를 선택합니다.
3. 연결 후 화면에 표시되는 IP 주소를 확인합니다.
4. 브라우저에서 `http://기기-IP/`를 열어 밝기, 야간 모드와 갱신 주기를 설정합니다.

공유기의 연결 기기 목록에서도 같은 이름을 사용합니다.

## 화면과 웹 설정

- 시장 시세 화면은 코인, 원/달러 및 스테이블코인, 국내 주식, ETF 순으로 전환됩니다. 시세와 미니 그래프에서 상승은 빨강, 하락은 파랑으로 표시합니다. LCD는 검정 바탕을 쓰며, 연결 중에는 화면 상단의 IP 주소에만 색 배경을 표시합니다.
- Raspberry Pi 화면은 CPU, RAM, 디스크, 온도를 2×2로 표시합니다. 큰 시계 화면은 날짜와 날씨를 보여 주고, 바깥 눈금으로 초를 표시합니다.
- 한국어 웹 설정에서 기기 이름과 IP를 확인하고, 기본 화면과 밝기, 화면 전환·데이터 갱신 주기, 야간 모드, Raspberry Pi 주소를 설정할 수 있습니다. 펌웨어 업데이트와 Wi-Fi 초기화는 **기기 관리**에 있습니다.
- **밤에 큰 시계 표시**를 끄고 저장하면 야간에 자동으로 열린 시계가 닫히고 기본 화면으로 돌아갑니다. 기본 화면에서 **큰 시계**를 직접 선택하면 시계가 표시됩니다. 야간 시작과 종료를 같은 시각으로 설정하면 야간 모드가 꺼집니다.

[LCD 미리보기](tools/ui_preview.html)는 브라우저에서 열 수 있습니다. 예시 데이터와 근사 글꼴을 사용합니다.

## Wi-Fi 연결이 끊겼을 때

Wi-Fi가 끊겨도 시장 페이지 전환과 시계는 계속 동작합니다. 기기는 자동 재연결을 시도하고, 연결이 돌아오면 데이터 갱신을 재개합니다. Ultra는 시세와 날씨 요청을 한 건씩 처리하고 요청 사이에 화면을 갱신합니다. 개별 요청이 지연되면 화면 전환이 잠시 늦어질 수 있습니다.

## 기기 정보 확인

같은 네트워크에서 `GET /info`를 호출하면 OTA 전에 기기 모델을 확인할 수 있습니다.

```bash
curl http://기기-IP/info
```

Ultra는 `Glance Ultra`와 `ESP8266`, Pro는 `Glance Pro`와 `ESP32`를 JSON으로 반환합니다. Wi-Fi 및 OTA 인증 정보는 포함하지 않습니다.

## OTA 업데이트

`src/main.cpp`의 `OTA_PASS`를 원하는 비밀번호로 설정한 뒤 빌드하세요. `http://기기-IP/update`에서 사용자명 `admin`과 현재 실행 중인 펌웨어의 비밀번호로 로그인해 새 `firmware.bin`을 업로드합니다. 새로 설정한 비밀번호는 업데이트 후 재부팅할 때부터 적용됩니다.

- Ultra는 `esp12e`에서 빌드한 `firmware.bin` 또는 같은 파일을 gzip으로 압축한 `firmware.bin.gz`를 사용할 수 있습니다. Pro에는 `esp32-pro`의 `firmware.bin`을 업로드합니다.
- 업로드 중 LCD 갱신이 잠시 멈출 수 있습니다. 완료 응답과 재부팅을 기다린 뒤 `/info`로 새 모델명을 확인합니다. 전송이 끝났는데 완료 응답이 없으면 재전송 전에 설정 페이지가 다시 열리는지 확인합니다.

## 설정 변경

- 표시 종목: `src/main.cpp`의 `coins`, `stocks`, `stocks2`, `dollar` 및 `marketQuotes`
- 날씨 위치: `src/main.cpp`의 `LAT`, `LON`
- 시간대: `src/main.cpp`의 `TZ_OFFSET_SEC`
- 화면 방향과 색상: `src/main.cpp`의 `ROTATION`, `INVERT_COLORS`

## Raspberry Pi 모니터

Raspberry Pi에서 다음 명령으로 에이전트를 실행합니다.

```bash
python3 pi_agent.py
```

Glance 설정 화면에서 표시 모드를 `Raspberry Pi`로 바꾸고 Raspberry Pi의 IP 주소와 포트 `8080`을 입력합니다.

## 터치 조작 (Pro / Ultra GPIO4 TTP223)

- 짧게 터치: Market 모드에서 다음 페이지
- 길게 터치: 모드 선택 메뉴 열기 또는 닫기
- 메뉴에서 짧게 터치: 다음 항목
- 메뉴에서 두 번 터치: 선택 확정

## 데이터 출처

- [Bithumb](https://apidocs.bithumb.com/): 암호화폐 원화 시세
- Yahoo Finance 비공식 chart endpoint: 국내 주식, 코스피, 환율
- [Open-Meteo](https://open-meteo.com/): 날씨

별도의 API 키는 필요하지 않습니다. Yahoo Finance endpoint는 비공식이므로 향후 요청 제한이나 동작 변경이 생길 수 있습니다.
