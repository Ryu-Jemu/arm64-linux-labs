# arm64-linux-labs

> ARM64 Linux 커널 모듈·프로세스 트리 순회 및 POSIX 멀티스레드 무교착 동기화 실습

- **수행 시기 / 형태**: `2026.03 – 2026.06` · 운영체제론 개인 실습 및 팀 프로젝트(팀장)
- **핵심 스택**: `C` · `Linux Kernel` · `pthread`

## 핵심 기능
- **커널 연결리스트·동적 메모리 모듈(`kernel-linked-list/`)**: `kmalloc`/`kfree` 할당과 `list_for_each_entry_safe` 기반 노드 안전 삭제 커널 모듈
- **프로세스 트리 DFS 순회 모듈(`kernel-process-tree/`)**: `init_task` 기준 자식·형제 `list_head` 재귀 탐색으로 프로세스 계층을 `dmesg`에 출력
- **Sleeping TA 동기화(`sleeping-ta-sync/`)**: 학생 `N`개·조교 `1`개 POSIX 스레드, Counting/Binary 세마포어 2종과 단일 `mutex` 기반 대기석(`0~3`) 제어

## 핵심 트러블슈팅 및 검증
- **뮤텍스-세마포어 결합 시 교착(Deadlock) 및 기상 누락 차단**
  - **원인**: 공유 대기석 카운터 보호용 `mutex`를 잡은 채 `sem_wait` 블로킹에 진입하면 상호 배제·순환 대기가 성립해 데드락 발생
  - **해결**: 단일 `mutex` 임계구역을 카운터 증감으로만 제한하고 `mutex_unlock` 이후 `sem_wait`를 호출하도록 분리, `waiting++` 선행 후 `sem_post` 순서 고정으로 Lost Wakeup 방지
- **ARM64(aarch64) Linux 6.10 커널 빌드·ABI 이식 해결 기록**
  - **부팅 실패 복구**: 커스텀 시스템콜 추가 커널 빌드 후 부팅 실패 원인을 NVMe·VMXNET3 드라이버 모듈 미적재 및 VM 메모리 부족으로 진단해 커널 내장 설정으로 해결
  - **x86 → ARM64 `ptrace` 이식**: x86 전용 `ORIG_RAX`/`SYS_open` 레지스터 인터페이스를 ARM64 `PTRACE_GETREGSET`(`NT_PRSTATUS`, `regs[8]`, `openat`) ABI로 전환해 시스템콜 추적 검증
- **저작권 준수 범위**: 교강사 재배포 금지 고지가 포함된 일부 학기 스켈레톤 파생 소스는 제외하고 자체 작성·비제한 모듈만 수록

## 빠른 실행
```bash
cd sleeping-ta-sync
make
./ta_problem
```

## 디렉터리 구조
```text
├── kernel-linked-list/    # kmalloc/kfree 및 list_for_each_safe 커널 모듈
├── kernel-process-tree/   # init_task 기반 프로세스 트리 DFS 순회 커널 모듈
└── sleeping-ta-sync/      # POSIX pthread · 세마포어 · 단일 mutex 동기화 구현
```
