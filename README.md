# c-motor-rt-sim

Pure C11 1 kHz virtual motor drive controller & real-time loop timing benchmark (macOS / POSIX).

## 프로젝트 목표
로봇 하위 제어에서 핵심이 되는 **1 kHz(1 ms) 고정 주기 타이밍**, **PID 피드백 제어**, **레지스터 비트 플래그 기반 상태머신 및 50 ms Watchdog 안전 정지**를 순수 C 언어로 직접 구현하고, 일반 구현(Before)과 개선 구현(After)의 차이를 수치와 그래프로 검증합니다.

## 빌드 및 실행
```bash
make run
```

## 실험 결과 (진행 중)

### 1. 1 kHz 주기 루프 타이밍 비교 (1000 ticks, 목표 1000.0 ms)
| 방식 | 실제 소요 시간 (ms) | 누적 드리프트 (ms) | 평균 지터 (µs) | 최대 지터 (µs) |
|---|---:|---:|---:|---:|
| Before (`usleep(1000)`) | 측정 후 기입 | 측정 후 기입 | 측정 후 기입 | 측정 후 기입 |
| After (절대시간 기준 보정) | Day 2 구현 예정 | - | - | - |

## 개발 진행 현황
- [x] Day 1: 1 kHz `usleep` 타이밍 드리프트·지터 측정
- [ ] Day 2: 절대시간 기준 주기 보정 루프 & 1축 가상 모터 물리 모델
- [ ] Day 3: PID 위치 제어기 구현 & CSV 로그 출력
- [ ] Day 4: 비트 플래그 레지스터 상태머신 & 50 ms Watchdog 안전 정지
- [ ] Day 5: Python(`matplotlib`) 기반 지터·추종 오차 비교 그래프 작성
