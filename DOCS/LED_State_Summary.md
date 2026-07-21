# LED State Mapping Summary (HT 프로젝트)

이 문서는 HT 장비의 동작 모드 및 상태(State Machine)에 따른 **LED 제어 매핑 기준**을 정의합니다. 
장비에는 총 3개의 LED (Red, Green, Orange)가 존재하며, 이를 활용해 사용자가 직관적으로 장비 상태를 파악할 수 있습니다.

## 1. 동작 모드 (Operation Mode) 분리
`DFGRegister[OP_MODE]` 레지스터 설정값에 따라 동작 모드가 나뉘며, **Orange LED(주황색)**가 이를 표시합니다.

| 모드 이름 | OP_MODE 값 | 🟠 Orange LED 상태 | 의미 |
| :--- | :--- | :--- | :--- |
| **Passive (자동 모드)** | `MODE_PASSIVE` (0) | **OFF** | 상태 머신 시퀀스에 의해 센서 감지/주기적 동작을 자동으로 수행 중 |
| **Active (수동 모드)** | `MODE_ACTIVE` (1) | **항상 ON** | 스위치(SW1) 및 강제 구동 등 사용자가 개입하는 매뉴얼 상태 |

---

## 2. 상태 머신 (State Machine) 분리
`htState` 값에 따른 장비의 실시간 상태를 **Red(빨강)**와 **Green(초록)** LED 조합으로 표시합니다. (Passive 모드 기준)

| 현재 상태 (htState) | 🔴 Red LED | 🟢 Green LED | 상태 상세 설명 |
| :--- | :--- | :--- | :--- |
| **STATE_BOOT_MEASURE** | OFF | **점멸 (빠르게)** | 부팅 직후 또는 강제 초기화(INIT) 중 기준 정전용량을 측정하며 대기하는 상태 |
| **STATE_NORMAL_IDLE** | OFF | **ON (또는 부드러운 숨쉬기)** | 센서가 이물질이나 성에를 감지하기 위해 정상 대기 중인 가장 안전한 상태 |
| **STATE_HEAT_1ST**<br>(1차 가열) | **ON (점등)** | OFF | 감지 조건 충족 또는 주기적 강제 구동으로 1차 히터 가동 중. 열이 발생하므로 위험(Red) 표시 |
| **STATE_HEAT_2ND**<br>(2차 가열) | **ON (점등)** | OFF | 1차 가열 종료 후, 설정값이 있을 경우 이어지는 2차 히터 가동 상태 |
| **STATE_DELAY_WAIT**<br>(쿨다운) | **점멸 (교차)** | **점멸 (교차)** | 히터 가동이 끝난 직후 잔열을 식히며 대기하는 상태 (Red와 Green 번갈아 깜빡임) |
| **STATE_MALFUNCTION**<br>(에러/고장) | **빠른 점멸** | OFF | 양불 판정 실패로 인한 파손/고장 감지 상태. 기기 작동을 정지하고 사용자에게 심각한 경고를 알림 |

---

## 3. 구현 방식 (코드 설계)
- 과거 `defaultTask`와 `TimerTask`가 분리되어 발생하던 타이머 점유 경쟁(Race Condition) 문제를 해결하기 위해, 두 Task를 `TimerTask` 하나로 병합하여 일관성 있게 제어합니다.
- 각 `case` 상태별로 진입 및 지속 시 `LED_ONOFF(LED_R, LED_ON)` 등의 함수와 카운터 변수를 활용하여 불빛을 통제합니다.
