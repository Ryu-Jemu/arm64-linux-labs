# arm64-linux-labs

- **한 줄 요약**: ARM64 Linux 커널 모듈·프로세스 트리 순회 및 POSIX 멀티스레드 무교착 동기화 실습
- **수행 시기 / 형태**: `2026.03 – 2026.06` · 운영체제론 개인 커널 실습 및 팀 프로젝트
- **핵심 스택**: `C` · `Linux Kernel` · `pthread`

## 실행 화면 및 동작 검증

<img src="docs/images/sleeping-ta-execution.svg" width="820" alt="Sleeping TA POSIX 멀티스레드 동기화 실제 컴파일 및 실행 출력" />

## 내 역할 및 수행 작업
- **역할**: 커널 자료구조·프로세스 트리 실습 모듈 2종 개인 단독 구현 및 Sleeping TA 멀티스레드 동기화 팀 프로젝트 팀장
- **수행 작업**
  - **[개인] 커널 연결리스트 동적 메모리 모듈(`kernel-linked-list/`)**: `kmalloc(GFP_KERNEL)` 할당 검사와 `list_for_each_entry_safe` 안전 해제 커널 모듈 작성
  - **[개인] 프로세스 트리 DFS 순회 모듈(`kernel-process-tree/`)**: `init_task` 기준 `children`·`sibling` `list_head` 재귀 탐색으로 프로세스 계층을 `dmesg`에 출력하는 모듈 구현
  - **[팀장] Sleeping TA 무교착 동기화 설계·구현(`sleeping-ta-sync/`)**: 학생 다중 스레드와 조교 단일 스레드 간 단일 `mutex` 임계구역 분리 및 POSIX `sem_t` 기상·상담 동기화 주도

## 핵심 기능
- **커널 영역 연결리스트 생성·안전 삭제**: 모듈 적재(`insmod`) 시 동적 노드를 연결하고 해제(`rmmod`) 시 포인터 파손 없이 전 노드를 회수
- **커널 태스크 계층 DFS 시각화**: 루트 태스크(`init_task`)부터 실행 중 프로세스의 부모-자식 트리를 깊이 우선 순회 출력(학습용 단일 스냅샷 모듈로 운영 커널 적용 시 `rcu_read_lock` 보호 및 16KB 커널 스택 깊이 한계 고려 필요)
- **대기석 상한(`3석`) 기반 조교-학생 스레드 조율**: 빈 대기석 유무에 따라 학생 대기·복귀와 조교 수면·상담 상태 전이를 무교착으로 제어

## 문제 해결 과정 및 성과
- **뮤텍스-세마포어 결합 데드락 및 기상 신호 누적 차단 (`sleeping-ta-sync/`)**
  - **문제 및 원인**: 대기석 카운터 보호용 `mutex`를 잡은 채 `sem_wait` 블로킹에 진입하면 조교·학생 스레드 간 순환 대기로 데드락이 발생하고, POSIX `sem_t` 카운팅 특성상 조교 기상 신호가 `1`을 초과해 누적될 위험 확인
  - **해결 과정**: `mutex` 임계구역을 카운터·상태 갱신으로만 제한하고 `mutex_unlock` 직후 `sem_wait`를 호출하도록 분리했으며, 조교 수면 상태 조건과 결합해 기상 신호 이진(`0/1`) 불변식 유지
  - **검증 및 성과**: 다중 학생 스레드 반복 도착·만석 이탈·조교 수면/기상 경합 시나리오에서 데드락·기아 현상 `0건` 완주 검증
- **커널 연결리스트 순회 중 메모리 해제 파손 및 오프셋 역참조 해결 (`kernel-*`)**
  - **문제 및 원인**: 일반 순회 매크로 내부에서 `kfree` 호출 시 다음 포인터 참조가 파손되고, `list_entry` 멤버 매핑 오용 시 잘못된 `task_struct` 주소 역참조 위험 발생
  - **해결 과정 및 성과**: `list_for_each_entry_safe` 다음 포인터 선보관 삭제와 정확한 멤버 오프셋 매핑을 적용해 `insmod`/`rmmod` 메모리 누수 없는 해제 및 `ps` 대조 트리 출력 검증 완료

## 빠른 실행
```bash
cd sleeping-ta-sync
make && ./ta_problem
```

## 디렉터리 구조
```text
├── kernel-linked-list/    # [개인] kmalloc/kfree 및 list_for_each_entry_safe 커널 모듈
├── kernel-process-tree/   # [개인] init_task 기반 프로세스 트리 DFS 순회 커널 모듈
├── sleeping-ta-sync/      # [팀장] POSIX pthread · sem_t · 단일 mutex 무교착 동기화
└── docs/images/           # 실제 멀티스레드 동기화 컴파일·실행 출력 캡처
```

## 관련 교과 실습 아카이브 노트 (배포 금지 스켈레톤 정책 준수로 소스 미수록)
- Linux `6.10` aarch64 커스텀 시스템콜 빌드 후 부팅 패닉 원인을 NVMe·VMXNET3 드라이버 모듈 미적재 및 VM 메모리 제약으로 진단해 커널 내장 설정으로 부팅 복구
- x86 `ORIG_RAX` 기반 `ptrace` 시스템콜 추적 실습을 ARM64 `PTRACE_GETREGSET`(`NT_PRSTATUS`, `regs[8]`, `openat`) ABI 구조체로 이식 검증
