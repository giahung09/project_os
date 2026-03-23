#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "procinfo.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return wait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int n;

  argint(0, &n);
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if(n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_trace(void)
{
  int mask;
  // Lấy tham số đầu tiên (index 0) từ không gian người dùng
  argint(0, &mask); 
  myproc()->trace_mask = mask;
  return 0;
}

uint64 sys_procinfo(void) {
  int pid;
  uint64 info_addr; // Địa chỉ con trỏ struct procinfo từ user
  struct procinfo info; // Tạo một cái hộp tạm trong kernel

  // SỬA Ở ĐÂY: Gọi trực tiếp không cần if, vì 2 hàm này kiểu void
  argint(0, &pid);
  argaddr(1, &info_addr);

  // Điền dữ liệu vào cái hộp tạm 'info'
  if(getprocinfo(pid, &info) < 0)
    return -1; // Báo lỗi nếu không tìm thấy tiến trình

  // Dùng copyout chép dữ liệu từ 'info' ra địa chỉ 'info_addr' của User
  if(copyout(myproc()->pagetable, info_addr, (char *)&info, sizeof(info)) < 0)
    return -1;

  return 0;
}

