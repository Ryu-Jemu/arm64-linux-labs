# arm64-linux-labs

> ARM64 Linux 커널 모듈·프로세스 트리 순회 및 POSIX 멀티스레드 무교착 동기화 실습

- **수행 시기 / 형태**: `2026.03 – 2026.06` · 운영체제론 개인 커널 실습(`kernel-*`) 및 팀 프로젝트 팀장(`sleeping-ta-sync/`)
- **핵심 스택**: `C` · `Linux Kernel` · `pthread`

## 핵심 기능
- **[개인 실습] 커널 연결리스트·동적 메모리 모듈(`kernel-linked-list/`)**: `kmalloc`/`kfree` 할당과 `list_for_each_entry_safe` 기반 노드 순회 중 안전 삭제 커널 모듈
- **[개인 실습] 프로세스 트리 DFS 순회 모듈(`kernel-process-tree/`)**: `init_task` 기준 자식·형제 `list_head` 재귀 탐색으로 프로세스 계층을 `dmesg`에 출력(학습용 단일 스냅샷 순회 실습으로 운영 커널 적용 시 `rcu_read_lock` 보호 및 16KB 커널 스택 깊이 한계 고려 필요)
- **[팀 프로젝트 · 팀장] Sleeping TA 무교착 동기화(`sleeping-ta-sync/`)**: 학생 `N`개·조교 `1`개 POSIX 스레드 환경에서 Counting/Binary 세마포어 2종과 단일 `mutex` 기반 대기석(`0~3`) 동기화 설계·구현 주도

## 핵심 트러블슈팅 및 검증
- **[팀 프로젝트] 뮤텍스-세마포어 결합 교착(Deadlock) 및 기상 신호 유실(Lost Wakeup) 차단**
  - **원인**: 공유 대기석 카운터 보호용 `mutex`를 보유한 채 `sem_wait` 대기에 진입하면 조교·학생 스레드 간 순환 대기가 성립해 데드락 발생
  - **해결**: 단일 `mutex` 임계구역을 카운터 증감으로만 한정하고 `mutex_unlock` 직후 `sem_wait`를 호출하도록 분리, `waiting++` 반영 후 `sem_post` 호출 순서를 고정해 다중 학생 스레드 반복 경합 환경에서 무교착 완주 검증
- **[개인/팀 실습 기록] ARM64 Linux 6.10 커널 부팅 복구 및 `ptrace` ABI 이식 (스켈레톤 제외로 코드 미수록)**
  - **해결**: 커스텀 시스템콜 커널 빌드 후 부팅 실패 원인을 NVMe·VMXNET3 드라이버 모듈 미적재로 진단해 커널 내장 설정으로 해결하고, x86 `ORIG_RAX` 기반 추적 코드를 ARM64 `PTRACE_GETREGSET`(`NT_PRSTATUS`, `regs[8]`, `openat`) ABI로 이식 검증(교강사 배포 금지 고지가 포함된 스켈레톤 파생 소스는 저장소에서 제외)

## 빠른 실행
```bash
cd sleeping-ta-sync
make && ./ta_problem
```

## 디렉터리 구조
```text
├── kernel-linked-list/    # [개인] kmalloc/kfree 및 list_for_each_entry_safe 커널 모듈
├── kernel-process-tree/   # [개인] init_task 기반 프로세스 트리 DFS 순회 커널 모듈
└── sleeping-ta-sync/      # [팀장] POSIX pthread · 세마포어 · 단일 mutex 무교착 동기화
```
