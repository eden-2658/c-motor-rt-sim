# c-motor-rt-sim

Pure C11 1 kHz virtual motor drive controller & real-time loop timing benchmark (macOS / POSIX).

## 프로젝트 목표
로봇 하위 제어에서 핵심이 되는 **1 kHz(1 ms) 고정 주기 타이밍**, **PID 피드백 제어**, **레지스터 비트 플래그 기반 상태머신 및 50 ms Watchdog 안전 정지**를 순수 C 언어로 직접 구현하고, 일반 구현(Before)과 개선 구현(After)의 차이를 수치와 그래프로 검증합니다.

## 빌드 및 실행
```bash
make timing   # 1 kHz 루프 타이밍 벤치마크 (Before vs After)
make motor    # 1축 가상 모터 물리 모델 개루프(Open-loop) 테스트
```

## 실험 결과

### 1. 1 kHz 주기 루프 타이밍 비교 (1000 ticks, 목표 1000.0 ms, macOS 측정)
| 방식 | 실제 소요 시간 | 누적 드리프트 | 평균 지터 | p50 지터 | p99 지터 | 최대 지터 |
|---|---:|---:|---:|---:|---:|---:|
| Before (`usleep(1000)`) | 1254.44 ms | +254.44 ms | 254.4 µs | 259 µs | 539 µs | 1237 µs |
| After 1 (절대시간 `usleep`) | 1000.21 ms | +0.21 ms | 28.3 µs | 5 µs | 246 µs | 760 µs |
| After 2 (절대시간 + 400 µs 하이브리드) | 1000.00 ms | +0.00 ms | 6.2 µs | 0 µs | 239 µs | 863 µs |

> **관찰 인사이트:** 절대시간 보정 + 하이브리드 대기로 누적 드리프트(`+254 ms → 0.00 ms`)와 평균 지터(`254 µs → 6 µs`)는 크게 줄었지만, 일반 OS(macOS) 스케줄러 선점 때문에 p99/최대 지터 스파이크(200~800 µs)는 여전히 발생함 → 실제 1 kHz 로봇 제어에 `PREEMPT_RT` 커널과 CPU 코어 격리가 필요한 이유를 실험으로 확인.

## 개발 진행 현황
- [x] Day 1: 1 kHz `usleep` 타이밍 드리프트·지터 측정
- [x] Day 2: 절대시간 기준 주기 보정 루프(Before/After) & 1축 가상 모터 물리 모델 (`motor.h/.c`)
- [ ] Day 3: PID 위치 제어기 구현 & CSV 로그 출력
- [ ] Day 4: 비트 플래그 레지스터 상태머신 & 50 ms Watchdog 안전 정지
- [ ] Day 5: Python(`matplotlib`) 기반 지터·추종 오차 비교 그래프 작성
