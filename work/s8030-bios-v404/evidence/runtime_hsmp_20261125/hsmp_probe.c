#define _GNU_SOURCE

#include <asm/amd_hsmp.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>


static double now_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1.0e9;
}


static int hsmp_query(int fd, uint32_t msg_id, uint16_t num_args,
                      uint32_t *args, uint16_t response_sz) {
    struct hsmp_message msg = {
        .msg_id = msg_id,
        .num_args = num_args,
        .response_sz = response_sz,
        .sock_ind = 0,
    };
    if (num_args > 0) {
        memcpy(msg.args, args, num_args * sizeof(uint32_t));
    }
    if (ioctl(fd, HSMP_IOCTL_CMD, &msg) != 0) {
        return -errno;
    }
    if (response_sz > 0) {
        memcpy(args, msg.args, response_sz * sizeof(uint32_t));
    }
    return 0;
}


static void print_query_error(const char *name, uint32_t msg_id, int error) {
    printf("%s,msg=0x%x,error=%d,%s\n",
           name, msg_id, -error, strerror(-error));
}


static int query_one(int fd, const char *name, uint32_t msg_id,
                     uint16_t num_args, uint16_t response_sz,
                     uint32_t *args) {
    int error = hsmp_query(fd, msg_id, num_args, args, response_sz);
    if (error != 0) {
        print_query_error(name, msg_id, error);
        return error;
    }
    return 0;
}


static void scan_dimms(int fd) {
    printf("section,dimm_addr,msg,status,raw\n");
    for (uint32_t address = 0; address < 256; ++address) {
        struct hsmp_message range = {
            .msg_id = HSMP_GET_DIMM_TEMP_RANGE,
            .num_args = 1,
            .response_sz = 1,
            .sock_ind = 0,
            .args = {address},
        };
        int range_error = ioctl(fd, HSMP_IOCTL_CMD, &range);
        if (range_error == 0) {
            printf("range,%u,dimm_temp_range,0,0x%08x\n",
                   address, range.args[0]);
        }

        struct hsmp_message power = {
            .msg_id = HSMP_GET_DIMM_POWER,
            .num_args = 1,
            .response_sz = 1,
            .sock_ind = 0,
            .args = {address},
        };
        int power_error = ioctl(fd, HSMP_IOCTL_CMD, &power);
        if (power_error == 0) {
            printf("power,%u,dimm_power,0,0x%08x\n",
                   address, power.args[0]);
        }

        struct hsmp_message thermal = {
            .msg_id = HSMP_GET_DIMM_THERMAL,
            .num_args = 1,
            .response_sz = 1,
            .sock_ind = 0,
            .args = {address},
        };
        int thermal_error = ioctl(fd, HSMP_IOCTL_CMD, &thermal);
        if (thermal_error == 0) {
            printf("thermal,%u,dimm_thermal,0,0x%08x\n",
                   address, thermal.args[0]);
        }
    }
}


static void probe_all(int fd) {
    uint32_t args[HSMP_MAX_MSG_LEN] = {0};

    args[0] = 0xDEADBEEF;
    if (query_one(fd, "test", HSMP_TEST, 1, 1, args) == 0) {
        printf("test,response=0x%08x\n", args[0]);
    }

    memset(args, 0, sizeof(args));
    if (query_one(fd, "smu_ver", HSMP_GET_SMU_VER, 0, 1, args) == 0) {
        printf("smu_ver,raw=0x%08x\n", args[0]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "proto_ver", HSMP_GET_PROTO_VER, 0, 1, args) == 0) {
        printf("proto_ver,raw=0x%08x,value=%u\n", args[0], args[0]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "socket_power", HSMP_GET_SOCKET_POWER,
                  0, 1, args) == 0) {
        printf("socket_power,mw=%u\n", args[0]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "socket_power_limit", HSMP_GET_SOCKET_POWER_LIMIT,
                  0, 1, args) == 0) {
        printf("socket_power_limit,mw=%u\n", args[0]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "socket_power_limit_max",
                  HSMP_GET_SOCKET_POWER_LIMIT_MAX,
                  0, 1, args) == 0) {
        printf("socket_power_limit_max,mw=%u\n", args[0]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "prochot", HSMP_GET_PROC_HOT, 0, 1, args) == 0) {
        printf("prochot,raw=0x%08x\n", args[0]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "fclk_mclk", HSMP_GET_FCLK_MCLK, 0, 2, args) == 0) {
        printf("fclk_mclk,fclk_mhz=%u,mclk_mhz=%u\n", args[0], args[1]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "cclk_throttle_limit",
                  HSMP_GET_CCLK_THROTTLE_LIMIT,
                  0, 1, args) == 0) {
        printf("cclk_throttle_limit,mhz=%u\n", args[0]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "c0_percent", HSMP_GET_C0_PERCENT,
                  0, 1, args) == 0) {
        printf("c0_percent,value=%u\n", args[0]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "ddr_bandwidth", HSMP_GET_DDR_BANDWIDTH,
                  0, 1, args) == 0) {
        printf("ddr_bandwidth,raw=0x%08x,max_gbps=%u,util_gbps=%u,percent=%u\n",
               args[0], (args[0] >> 20) & 0xfff,
               (args[0] >> 8) & 0xfff, args[0] & 0xff);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "temp_monitor", HSMP_GET_TEMP_MONITOR,
                  0, 1, args) == 0) {
        unsigned integer = (args[0] >> 8) & 0xff;
        unsigned fraction = (args[0] >> 5) & 0x7;
        printf("temp_monitor,raw=0x%08x,value_c=%u.%u\n",
               args[0], integer, fraction);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "socket_freq_limit", HSMP_GET_SOCKET_FREQ_LIMIT,
                  0, 1, args) == 0) {
        printf("socket_freq_limit,raw=0x%08x,mhz=%u,source_mask=0x%04x\n",
               args[0], (args[0] >> 16) & 0xffff, args[0] & 0xffff);
    }
    memset(args, 0, sizeof(args));
    args[0] = 0;
    if (query_one(fd, "cclk_core_limit", HSMP_GET_CCLK_CORE_LIMIT,
                  1, 1, args) == 0) {
        printf("cclk_core_limit,apic=0,mhz=%u\n", args[0]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "rails_svi", HSMP_GET_RAILS_SVI,
                  0, 1, args) == 0) {
        printf("rails_svi,mw=%u\n", args[0]);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "socket_fmax_fmin", HSMP_GET_SOCKET_FMAX_FMIN,
                  0, 1, args) == 0) {
        printf("socket_fmax_fmin,fmax_mhz=%u,fmin_mhz=%u\n",
               (args[0] >> 16) & 0xffff, args[0] & 0xffff);
    }
    memset(args, 0, sizeof(args));
    if (query_one(fd, "metric_table_ver", HSMP_GET_METRIC_TABLE_VER,
                  0, 1, args) == 0) {
        printf("metric_table_ver,raw=0x%08x,value=%u\n", args[0], args[0]);
    }
}


static void monitor(int fd, double duration) {
    double start = now_seconds();
    printf("elapsed_s,fclk_mhz,mclk_mhz,temp_c,socket_power_mw,"
           "prochot,ddr_max_gbps,ddr_util_gbps,ddr_percent,"
           "cclk_limit_mhz,c0_percent\n");
    while (now_seconds() - start < duration) {
        uint32_t args[HSMP_MAX_MSG_LEN] = {0};
        uint32_t fclk = 0;
        uint32_t mclk = 0;
        uint32_t temp = 0;
        uint32_t power = 0;
        uint32_t prochot = 0;
        uint32_t ddr = 0;
        uint32_t cclk = 0;
        uint32_t c0 = 0;

        if (hsmp_query(fd, HSMP_GET_FCLK_MCLK, 0, args, 2) == 0) {
            fclk = args[0];
            mclk = args[1];
        }
        memset(args, 0, sizeof(args));
        if (hsmp_query(fd, HSMP_GET_TEMP_MONITOR, 0, args, 1) == 0) {
            temp = args[0];
        }
        memset(args, 0, sizeof(args));
        if (hsmp_query(fd, HSMP_GET_SOCKET_POWER, 0, args, 1) == 0) {
            power = args[0];
        }
        memset(args, 0, sizeof(args));
        if (hsmp_query(fd, HSMP_GET_PROC_HOT, 0, args, 1) == 0) {
            prochot = args[0];
        }
        memset(args, 0, sizeof(args));
        if (hsmp_query(fd, HSMP_GET_DDR_BANDWIDTH, 0, args, 1) == 0) {
            ddr = args[0];
        }
        memset(args, 0, sizeof(args));
        if (hsmp_query(fd, HSMP_GET_CCLK_THROTTLE_LIMIT,
                       0, args, 1) == 0) {
            cclk = args[0];
        }
        memset(args, 0, sizeof(args));
        if (hsmp_query(fd, HSMP_GET_C0_PERCENT, 0, args, 1) == 0) {
            c0 = args[0];
        }

        printf("%.3f,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u\n",
               now_seconds() - start, fclk, mclk, temp, power, prochot,
               (ddr >> 20) & 0xfff, (ddr >> 8) & 0xfff, ddr & 0xff,
               cclk, c0);
        fflush(stdout);
        usleep(500000);
    }
}


int main(int argc, char **argv) {
    int fd = open("/dev/hsmp", O_RDONLY);
    if (fd < 0) {
        perror("open /dev/hsmp");
        return 2;
    }
    if (argc > 1 && strcmp(argv[1], "monitor") == 0) {
        double duration = argc > 2 ? atof(argv[2]) : 10.0;
        monitor(fd, duration);
    } else if (argc > 1 && strcmp(argv[1], "dimm-scan") == 0) {
        scan_dimms(fd);
    } else {
        probe_all(fd);
    }
    close(fd);
    return 0;
}
