#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>

// 这是 Windows msvcrt.dll 内部写死的三个 LCG 参数
#define LCG_A 214013
#define LCG_C 2531011
#define LCG_M 4294967296ULL // 2的32次方 (使用 unsigned int 溢出自动实现求模)

int main() {
    // 1. 系统准备阶段：假装我们是一个受害者系统
    // 使用当前时间作为种子，确保每次运行都不一样
    srand((unsigned)time(NULL));

    // 受害者系统生成了 5 个随机数
    // 假设攻击者只能看到这几个输出结果
    uint32_t out1 = rand();
    uint32_t out2 = rand();
    uint32_t out3 = rand();
    uint32_t out4 = rand();
    uint32_t out5 = rand();

    printf("========================================\n");
    printf("[受害者系统] 生成的连续随机数:\n");
    printf("第1个: %u\n", out1);
    printf("第2个: %u\n", out2);
    printf("第3个: %u\n", out3);
    printf("第4个: %u\n", out4);
    printf("第5个: %u\n", out5);
    printf("========================================\n\n");

    // 2. 预言师 (alphabeta.cc) 介入阶段
    printf("[预言师系统] 正在截获前两个输出: %u 和 %u...\n", out1, out2);
    printf("[预言师系统] 启动低 16 位暴力破解 (最多穷举 65536 次)...\n");

    uint32_t cracked_state = 0;
    int found = 0;

    // 穷举低 16 位 (0 到 65535)
    for (uint32_t lower_bits = 0; lower_bits <= 0xFFFF; lower_bits++) {
        
        // 拼凑出可能的 32 位内部状态：
        // out1 是高位部分，需要左移 16 位。然后加上我们正在猜的低 16 位
        uint32_t guessed_state = (out1 << 16) | lower_bits;
        
        // 根据 LCG 公式计算下一个状态
        // 注意：在 C 语言中，uint32_t 溢出等同于对 2^32 取模，完美契合算法
        uint32_t next_state = guessed_state * LCG_A + LCG_C;
        
        // 模拟 Windows rand() 的输出逻辑：右移 16 位，并且只保留 15 位 (0x7FFF)
        uint32_t predicted_out2 = (next_state >> 16) & 0x7FFF;
        
        // 如果预测的输出等于系统真实的第二个输出，需进一步用 out3 校验
        if (predicted_out2 == out2) {
            // 继续推演一步，计算 predicted_out3
            uint32_t next_state2 = next_state * LCG_A + LCG_C;
            uint32_t predicted_out3 = (next_state2 >> 16) & 0x7FFF;

            // 只有 out3 也匹配，才是真正的内部状态（排除假碰撞）
            if (predicted_out3 == out3) {
                cracked_state = next_state; // 记录下此刻真正的内部状态
                found = 1;
                printf("[!] 破解成功！out2+out3 双重验证通过，低位: %u\n", lower_bits);
                break;
            }
            // 否则是假碰撞，继续穷举
        }
    }

    if (!found) {
        printf("破解失败，这不应该发生...\n");
        return 1;
    }

    // 3. 预言未来阶段
    printf("\n========================================\n");
    printf("[预言师系统] 内部状态已完全接管。\n");
    printf("[预言师系统] 开始预测系统的第 3, 4, 5 个随机数：\n");

    // 根据刚刚推断出的内部状态，推算未来
    for (int i = 3; i <= 5; i++) {
        cracked_state = cracked_state * LCG_A + LCG_C;
        uint32_t prediction = (cracked_state >> 16) & 0x7FFF;
        printf("预测第%d个: %u\n", i, prediction);
    }
    printf("========================================\n");

    return 0;
}