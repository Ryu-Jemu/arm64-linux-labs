# arm64-linux-labs

- **한 줄 요약**: ARM64 Linux 커널 모듈·프로세스 트리 순회 및 POSIX 멀티스레드 무교착 동기화 실습
- **수행 시기 / 형태**: `2026.03 – 2026.06` · 운영체제론 개인 커널 실습 및 팀 프로젝트
- **본인 담당**: [개인 실습] 커널 연결리스트·프로세스 트리 DFS 커널 모듈 2종 단독 구현 / [팀 프로젝트 팀장] Sleeping TA POSIX 동기화 불변식 설계·구현 주도
- **핵심 스택**: `C` · `Linux Kernel` · `pthread`

## 핵심 기능
- **[개인 실습] 커널 연결리스트·동적 메모리 모듈(`kernel-linked-list/`)**: `kmalloc(GFP_KERNEL)`/`kfree` 할당과 `list_for_each_entry_safe` 기반 순회 중 노드 안전 삭제 커널 모듈
- **[개인 실습] 프로세스 트리 DFS 순회 모듈(`kernel-process-tree/`)**: `init_task` 기준 자식·형제 `list_head` 재귀 탐색으로 프로세스 계층을 `dmesg`에 출력(단일 스냅샷 학습 모듈로 운영 커널 확장 시 `rcu_read_lock` 보호 및 16KB 커널 스택 깊이 한계 고려 필요)
- **[팀 프로젝트 · 팀장] Sleeping TA 무교착 동기화(`sleeping-ta-sync/`)**: 학생 다중 스레드·조교 단일 스레드 환경에서 POSIX `sem_t` 세마포어 2종과 단일 `mutex` 기반 대기석(`0~3`) 제어

## 핵심 트러블슈팅 및 검증
- **[팀 프로젝트] 뮤텍스-세마포어 결합 교착 차단 및 기상 신호 이진 불변식 유지**
  - **원인**: 대기석 카운터 보호용 `mutex`를 보유한 채 `sem_wait` 대기에 진입하면 순환 대기로 데드락이 발생하고, POSIX `sem_t` 카운팅 특성상 조교 기상 신호가 `1`을 초과해 누적될 위험 존재
  - **해결**: `mutex` 임계구역을 상태·대기석 카운터 갱신으로만 제한하고 `mutex_unlock` 직후 `sem_wait`를 호출하도록 분리, 조교 수면 상태 조건과 결합해 기상 세마포어 이진(`0/1`) 불변식을 유지하며 다중 학생 스레드 반복 경합 완주 검증
- **[개인 실습] 커널 연결리스트 순회 중 메모리 해제 파손 및 오프셋 역참조 방지**
  - **원인**: 일반 연결리스트 순회 매크로 내부에서 `kfree` 호출 시 다음 노드 포인터 참조가 파손되고, `list_entry` 멤버 매핑 오용 시 잘못된 `task_struct` 주소 역참조 위험 발생
  - **해결 및 검증**: `kmalloc` 반환 검사, `list_entry` 멤버 인자 보정 및 `list_for_each_entry_safe` 다음 포인터 선보관 안전 삭제를 적용한 뒤 `insmod`/`rmmod`·`dmesg` 및 `ps` 프로세스 계층 대조 검증

## 빠른 실행
```bash
cd sleeping-ta-sync
make && ./ta_problem
```

## 디렉터리 구조
```text
├── kernel-linked-list/    # [개인] kmalloc/kfree 및 list_for_each_entry_safe 커널 모듈
├── kernel-process-tree/   # [개인] init_task 기반 프로세스 트리 DFS 순회 커널 모듈
└── sleeping-ta-sync/      # [팀장] POSIX pthread · sem_t · 단일 mutex 무교착 동기화
```

## 관련 교과 실습 아카이브 노트 (배포 금지 스켈레톤 정책 준수로 소스 미수록)
- Linux `6.10` aarch64 커스텀 시스템콜 빌드 후 부팅 패닉 원인을 NVMe·VMXNET3 드라이버 모듈 미적재 및 VM 메모리 제약으로 진단해 커널 내장 설정으로 부팅 복구
- x86 `ORIG_RAX` 기반 `ptrace` 시스템콜 추적 실습을 ARM64 `PTRACE_GETREGSET`(`NT_PRSTATUS`, `regs[8]`, `openat`) ABI 구조체로 이식 검증
