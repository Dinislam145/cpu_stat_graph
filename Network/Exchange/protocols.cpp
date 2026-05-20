#include "protocols.h"

#include <QtEndian>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void pack_core_stat(char *msg, const struct core_stat_protocol *stat){
  if(!msg || !stat){
    return;
  }

  uint64_t *ptr = (uint64_t*)msg;

  ptr[0] = qToBigEndian(stat->user);
  ptr[1] = qToBigEndian(stat->nice);
  ptr[2] = qToBigEndian(stat->system);
  ptr[3] = qToBigEndian(stat->idle);
  ptr[4] = qToBigEndian(stat->iowait);
  ptr[5] = qToBigEndian(stat->irq);
  ptr[6] = qToBigEndian(stat->softirq);
  ptr[7] = qToBigEndian(stat->steal);
  ptr[8] = qToBigEndian(stat->guest);
  ptr[9] = qToBigEndian(stat->guest_nice);
}

void unpack_core_stat(const char *msg, struct core_stat_protocol *stat){
  if(!msg || !stat){
    return;
  }

  const uint64_t *ptr = (const uint64_t*)msg;

  stat->user       = qFromBigEndian(ptr[0]);
  stat->nice       = qFromBigEndian(ptr[1]);
  stat->system     = qFromBigEndian(ptr[2]);
  stat->idle       = qFromBigEndian(ptr[3]);
  stat->iowait     = qFromBigEndian(ptr[4]);
  stat->irq        = qFromBigEndian(ptr[5]);
  stat->softirq    = qFromBigEndian(ptr[6]);
  stat->steal      = qFromBigEndian(ptr[7]);
  stat->guest      = qFromBigEndian(ptr[8]);
  stat->guest_nice = qFromBigEndian(ptr[9]);
}

char *pack_cpu_stat(const struct cpu_stat_protocol *stat){
  if(!stat){
    return nullptr;
  }

  size_t total_size = size_cpu_stat(stat);

  char *msg = (char*)malloc(total_size);
  char *fill_ptr = msg;
  if(!msg){
    return nullptr;
  }

  {
    uint16_t net_val = qToBigEndian(stat->cores_count);
    memcpy(fill_ptr, &net_val, sizeof(net_val));
    fill_ptr += sizeof(net_val);
  }

  for(int i = 0; i <= stat->cores_count; i++){
    pack_core_stat(fill_ptr, &(stat->cores_stat[i]));
    fill_ptr += size_core_stat(nullptr);
  }

  return msg;
}

void unpack_cpu_stat(const char *msg, struct cpu_stat_protocol *stat){
  if(!msg || !stat){
    return;
  }

  const char *ptr = msg;

  uint16_t net_val;
  memcpy(&net_val, ptr, sizeof(net_val));
  ptr += sizeof(net_val);
  stat->cores_count = qFromBigEndian(net_val);
  free(stat->cores_stat);
  stat->cores_stat = (core_stat_protocol*)malloc((1 + stat->cores_count) * sizeof(core_stat_protocol));

  for(int i = 0; i <= stat->cores_count; i++){
      unpack_core_stat(ptr, &(stat->cores_stat[i]));
      ptr += size_core_stat(nullptr);
  }
}
