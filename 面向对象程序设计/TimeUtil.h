#pragma once
#ifndef TIMEUTIL_H
#define TIMEUTIL_H

#include <string>
#include <ctime>

// ============================================================
// TimeUtil：时间工具类
//
//   借出日期、应还日期、逾期天数的计算都集中在这里。
//   为了方便演示（不用真的等 30 天），加了一个"模拟时间偏移"：
//   now() = 真实时间 + 已经推进的天数。
// ============================================================
class TimeUtil {
private:
    static int offsetDays;          // 模拟时间已经推进了多少天

public:
    static time_t now();            // 当前时间（含模拟偏移）
    static void   advance(int days);  // 模拟时间向前推进 days 天

    static std::string toString(time_t t);                      // 转成 2026-12-08
    static int         daysBetween(time_t later, time_t earlier); // later 比 earlier 晚几天
    static time_t      addDays(time_t base, int days);            // base 往后 days 天
};

#endif
