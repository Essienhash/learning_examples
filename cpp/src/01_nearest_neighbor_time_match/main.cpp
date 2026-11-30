// #include <iostream>
// #include <fstream>
// #include <sstream>
// #include <string>
// #include <vector>
// #include "time_nearest_neighbor_matcher.h"

// int main()
// {
//     std::ifstream file("datasets/synthetic/camera_clean.csv");
//     if (!file.is_open())
//     {
//         std::cerr << "Failed to open file\n";
//         return 1;
//     }

//     std::string line;
//     if (!std::getline(file, line)) // 跳过表头
//     {
//         std::cerr << "Empty file\n";
//         return 1;
//     }

//     std::vector<std::int64_t> timestamps;
//     int lineNo = 1;

//     while (std::getline(file, line))
//     {
//         ++lineNo;
//         if (line.empty()) continue;

//         std::istringstream ss(line);
//         std::string col1, col2;
//         if (!std::getline(ss, col1, ',') || !std::getline(ss, col2, ','))
//         {
//             std::cerr << "[error] line " << lineNo << ": missing column\n";
//             continue;
//         }
//         if (col2.empty())
//         {
//             std::cerr << "[warn] line " << lineNo << ": empty timestamp\n";
//             continue;
//         }

//         try
//         {
//             std::size_t pos = 0;
//             std::int64_t ts = std::stoll(col2, &pos);
//             if (pos != col2.size())
//                 throw std::invalid_argument("trailing chars");
//             timestamps.push_back(ts);
//         }
//         catch (const std::exception& e)
//         {
//             std::cerr << "[error] line " << lineNo
//                       << ": bad timestamp \"" << col2
//                       << "\" (" << e.what() << ")\n";
//         }
//     }

//     // 假设相机时间戳
//     std::int64_t t_camera = 1234567890;
//     const std::uint64_t maxDiff = 50'000'000; // 50ms，按实际单位调整

//     NearestResult r = findNearestLinear(timestamps, t_camera, maxDiff);
//     if (r.found)
//         std::cout << "nearest index = " << r.index
//                   << ", diff = " << r.diff << "\n";
//     else
//         std::cout << "no match within threshold\n";

//     return 0;
// }