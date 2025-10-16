#include "PolyUtils/poly_utils.h"

namespace polyutils
{ 
    int getMaxBitsNum(int num) {
        if (num == 0) return 1;
            if (num < 0) num = -num;  // 处理负数
            return static_cast<int>(log10(num)) + 1;
    }
 // 将整数格式化为固定宽度的字符串，前面补零
    std::string formatInteger(int num, int width) {
        std::ostringstream oss;
        oss << std::setw(width) << std::setfill('0') << num;
        return oss.str();
    }
    std::string formatFloat(float num,int width) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(width) << num;
    return oss.str();
 }
}