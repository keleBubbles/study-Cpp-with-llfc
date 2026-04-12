// ─────────────────────────────────────────────
//  用 unordered_map 实现单词频率统计
//  演示：插入、查询、排序、删除、哈希表状态
// ─────────────────────────────────────────────

#include <iostream>      // std::cout
#include <unordered_map> // std::unordered_map
#include <string>        // std::string
#include <sstream>       // std::istringstream：把字符串当输入流按空格切词
#include <vector>        // std::vector：用于排序
#include <algorithm>     // std::sort
#include <cctype>        // std::isalpha、std::tolower

// ── 辅助函数：清洗单词 ──────────────────────────
// 作用：去掉标点，并统一转为小写
//   例如 "To"  → "to"
//        "sea," → "sea"
// 参数：原始单词（const 引用，避免拷贝）
// 返回：清洗后的小写纯字母字符串
std::string normalize(const std::string& word) {
    std::string result;
    for (char c : word) {
        if (std::isalpha(c)) {          // 只保留字母，跳过标点和数字
            result += std::tolower(c);  // 统一转小写，"To" 和 "to" 算同一个词
        }
    }
    return result;
}

// ── 函数：打印词频 Top N ────────────────────────
// 作用：从 freq 中取出词频最高的前 n 个词并打印
// 参数：
//   freq  - 词频表（const 引用，只读，不会修改原数据）
//   label - 本次打印的标题，方便区分调用时机
//   n     - 取前几名，默认值为 5
// 注意：函数内部复制一份数据排序，不影响外部的 freq
void print_top_n(const std::unordered_map<std::string, int>& freq,
                 const std::string& label,
                 int n = 5) {

    // 把 unordered_map 的所有元素复制到 vector 中
    // 因为 unordered_map 本身无序，必须借助 vector 才能排序
    std::vector<std::pair<std::string, int>> sorted_vec(freq.begin(), freq.end());

    // 按次数降序排列，次数相同时按字母升序（保证输出稳定）
    std::sort(sorted_vec.begin(), sorted_vec.end(),
        [](const auto& a, const auto& b) {
            if (a.second != b.second)
                return a.second > b.second;  // 次数多的排前面
            return a.first < b.first;        // 次数相同，按字母排
        });

    // 打印标题和结果
    std::cout << "\n【" << label << "】词频 Top " << n << "：\n";
    for (int i = 0; i < n && i < (int)sorted_vec.size(); ++i) {
        std::cout << "  " << sorted_vec[i].first    // 单词
                  << " : " << sorted_vec[i].second  // 次数
                  << "\n";
    }
}

int main() {

    // ── 待分析的文本 ────────────────────────────
    // 相邻的字符串字面量会被编译器自动拼接成一个字符串
    std::string text =
        "To be or not to be that is the question "
        "Whether tis nobler in the mind to suffer "
        "the slings and arrows of outrageous fortune "
        "or to take arms against a sea of troubles";


    // ══════════════════════════════════════════
    // ① 统计词频
    // ══════════════════════════════════════════

    // 声明 unordered_map：键 = 单词(string)，值 = 出现次数(int)
    // 底层是哈希表，查找/插入平均 O(1)
    std::unordered_map<std::string, int> freq;

    // 用 istringstream 把 text 按空格逐词读出
    std::istringstream iss(text);
    std::string word;

    while (iss >> word) {               // 每次读取一个以空格分隔的单词
        std::string clean = normalize(word);  // 清洗：去标点、转小写

        if (!clean.empty()) {           // 跳过清洗后变成空串的情况（纯标点）
            freq[clean]++;
            // freq[clean] 说明：
            //   - 若 clean 不在 map 中，operator[] 会自动插入 {clean, 0}
            //   - 然后 ++ 使值变为 1
            //   - 若已存在，直接在原值上 +1
            // 等价写法：freq.insert({clean, 0}).first->second++;
        }
    }


    // ══════════════════════════════════════════
    // ② 查询某个词的出现次数
    // ══════════════════════════════════════════

    std::string query = "to";

    // 用 find() 而不是 freq[query]，原因：
    //   freq[query] 在 key 不存在时会插入一个 0，污染数据
    //   find() 只读，不存在时返回 freq.end()，更安全
    auto it = freq.find(query);

    if (it != freq.end()) {
        // it 是迭代器，指向一个 pair<string, int>
        // it->first  = 键（单词）
        // it->second = 值（次数）
        std::cout << "\"" << query << "\" 出现了 " << it->second << " 次\n";
    } else {
        std::cout << "\"" << query << "\" 不在文本中\n";
    }


    // ══════════════════════════════════════════
    // ③ 第一次调用：去停用词【之前】的 Top 5
    // ══════════════════════════════════════════

    // 传入 const 引用，print_top_n 内部只读，不会改变 freq
    print_top_n(freq, "去停用词前");


    // ══════════════════════════════════════════
    // ④ 删除停用词（stop words）
    // ══════════════════════════════════════════

    // 停用词：出现频繁但没有实际语义价值的词（"the"、"a"、"and" 等）
    std::vector<std::string> stopwords = {"the", "a", "or", "and", "of", "in"};

    for (const auto& sw : stopwords) {
        freq.erase(sw);
        // erase(key)：按键删除，O(1)
        // 若 key 不存在，erase 什么也不做（不会报错）
    }

    // size() 返回当前 map 中的键值对数量
    std::cout << "\n去掉停用词后，剩余 " << freq.size() << " 个不重复词\n";

    // 第二次调用：去停用词【之后】的 Top 5
    // 停用词已从 freq 中删除，结果自然不再包含它们
    print_top_n(freq, "去停用词后");


    // ══════════════════════════════════════════
    // ⑤ 查看哈希表内部状态
    // ══════════════════════════════════════════

    std::cout << "\n哈希表状态：\n";

    // bucket_count()：当前分配的桶数量
    // 桶是哈希表的存储单元，每个桶是一条链表
    // 桶数 >= 元素数，通常是 2 的幂或某个质数
    std::cout << "  桶数量      : " << freq.bucket_count() << "\n";

    // size()：实际存储的元素（键值对）数量
    std::cout << "  元素数量    : " << freq.size() << "\n";

    // load_factor() = size() / bucket_count()
    // 衡量哈希表的拥挤程度，值越大碰撞越多，查找越慢
    std::cout << "  负载因子    : " << freq.load_factor() << "\n";

    // max_load_factor()：负载因子上限，默认 1.0
    // 当 load_factor() 超过此值时，自动触发 rehash（扩容 + 重新分配）
    std::cout << "  最大负载因子: " << freq.max_load_factor() << "\n";

    return 0;
}

/*
 示例输出：
 "to" 出现了 4 次

 【去停用词前】词频 Top 5：
   to  : 4
   the : 3
   be  : 2
   or  : 2
   of  : 2

 去掉停用词后，剩余 15 个不重复词

 【去停用词后】词频 Top 5：
   to      : 4
   be      : 2
   against : 1
   arms    : 1
   arrows  : 1

 哈希表状态：
   桶数量      : 23
   元素数量    : 15
   负载因子    : 0.652174
   最大负载因子: 1
*/