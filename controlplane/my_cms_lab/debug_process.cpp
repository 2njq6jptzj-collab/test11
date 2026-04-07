#include <iostream>
#include <unistd.h>
#include <iomanip>
#include "common.h"
#include "color.h"
#include "my_cms_lab_tables.h"
#include "types_constant.h"

#define CMS_WIDTH 4096

// 打印全局调试计数器，确认数据面收到了包
void PrintDebug_counter() {
    ndi_status_t np_status; // <--- 【修复点 1】：提前声明状态变量供 ENTRY_GET 宏使用

    Debug_counter dc;
    Debug_counter::Entry dcEntry;
    dcEntry.data.counter_data.valid = true;

    std::cout << GREEN << "\n--- 全局报文统计 ---" << NONE << std::endl;
    for (int i = 0; i < 10; i++) {
        dcEntry.key.counter_index = i;
        ENTRY_GET(dc, dcEntry);
        if(dcEntry.data.counter_data.value > 0) {
            std::cout << YELLOW << "Debug_Counter [" << i << "]: " 
                      << dcEntry.data.counter_data.value << " packets" << NONE << std::endl;
        }
    }
}

// 扫描 CMS 的 3 行桶，提取非零值，并计算 Min 估算值
void PrintCmsResult() {
    ndi_status_t np_status; // <--- 【修复点 2】：提前声明状态变量供 ENTRY_GET 宏使用

    Cms_row0 r0; Cms_row0::Entry e0; e0.data.counter_data.valid = true;
    Cms_row1 r1; Cms_row1::Entry e1; e1.data.counter_data.valid = true;
    Cms_row2 r2; Cms_row2::Entry e2; e2.data.counter_data.valid = true;

    uint32_t min_estimate = 0xFFFFFFFF;
    bool found_flow = false;

    std::cout << GREEN << "\n--- Count-Min Sketch 硬件统计结果 ---" << NONE << std::endl;

    // 扫描第一行
    for(int i = 0; i < CMS_WIDTH; i++) {
        e0.key.counter_index = i;
        ENTRY_GET(r0, e0);
        if(e0.data.counter_data.value > 0) {
            std::cout << YELLOW << "[Row 0] 命中 Bucket 索引: " << std::setw(4) << i 
                      << " -> 计数值: " << e0.data.counter_data.value << NONE << std::endl;
            if(e0.data.counter_data.value < min_estimate) min_estimate = e0.data.counter_data.value;
            found_flow = true;
        }
    }

    // 扫描第二行
    for(int i = 0; i < CMS_WIDTH; i++) {
        e1.key.counter_index = i;
        ENTRY_GET(r1, e1);
        if(e1.data.counter_data.value > 0) {
            std::cout << YELLOW << "[Row 1] 命中 Bucket 索引: " << std::setw(4) << i 
                      << " -> 计数值: " << e1.data.counter_data.value << NONE << std::endl;
            if(e1.data.counter_data.value < min_estimate) min_estimate = e1.data.counter_data.value;
        }
    }

    // 扫描第三行
    for(int i = 0; i < CMS_WIDTH; i++) {
        e2.key.counter_index = i;
        ENTRY_GET(r2, e2);
        if(e2.data.counter_data.value > 0) {
            std::cout << YELLOW << "[Row 2] 命中 Bucket 索引: " << std::setw(4) << i 
                      << " -> 计数值: " << e2.data.counter_data.value << NONE << std::endl;
            if(e2.data.counter_data.value < min_estimate) min_estimate = e2.data.counter_data.value;
        }
    }

    if(found_flow) {
        std::cout << RED << "\n=> [CMS 算法结果] 目标流的发包量估算值 (取Min): " 
                  << min_estimate << NONE << std::endl;
    } else {
        std::cout << RED << "\n=> CMS 桶全为空，没有收到任何统计数据。" << NONE << std::endl;
    }
}

// 简单的交互式菜单
void DebugProcess() {
    char input;
    std::cout << GREEN << "CMS Control Plane Started Successfully." << NONE << std::endl;

    while (1) {
        std::cout << BLUE << "\n输入指令: [r] 读取CMS结果  [q] 退出程序" << NONE << std::endl;
        std::cin >> input;

        if (input == 'r' || input == 'R') {
            PrintDebug_counter();
            PrintCmsResult();
        } else if (input == 'q' || input == 'Q') {
            std::cout << RED << "Exiting..." << NONE << std::endl;
            break;
        } else {
            std::cout << RED << "Invalid input." << NONE << std::endl;
        }
    }
}