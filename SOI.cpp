#include <iostream>
#include <fstream>
#include <vector>
#include <string>
std::vector<size_t> findAllSOI(const std::vector<char> &data)
{
    std::vector<size_t> positions;
    for (size_t i = 0; i + 1 < data.size(); ++i)
    {
        if (static_cast<unsigned char>(data[i]) == 0xFF && static_cast<unsigned char>(data[i + 1]) == 0xD8)
        {
            positions.push_back(i);
        }
    }
    return positions;
}
bool fixJPEGFile(const std::string &filename)
{
    std::ifstream inFile(filename, std::ios::binary | std::ios::ate);
    if (!inFile)
    {
        std::cerr << "无法打开文件:" << filename<< std::endl;
        return false;
    }
    std::streamsize size = inFile.tellg();
    inFile.seekg(0, std::ios::beg);
    std::vector<char> data(static_cast<unsigned long>(size));
    if (!inFile.read(data.data(), size))
    {
        std::cerr << "读取文件:" << filename << "失败" << std::endl;
        return false;
    }
    inFile.close();
    // 查找所有 SOI
    auto soiList = findAllSOI(data);
    if (soiList.size() < 2)
    {
        std::cerr << "文件:" << filename << " 中未找到两个SOI" << std::endl;
        return false;
    }
    size_t secondSOI = soiList[1];
    data[secondSOI] = static_cast<char>(0xFF);
    data[secondSOI + 1] = static_cast<char>(0xD9);
    std::ofstream outFile(filename, std::ios::binary | std::ios::trunc);
    if (!outFile)
    {
        std::cerr << "无法打开文件:" << filename << std::endl;
        return false;
    }
    outFile.write(data.data(), static_cast<long>(data.size()));
    outFile.close();
    return true;
}
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout<< "缺参" << std::endl;
        return 0;
    }
    else
    {
        for (int i = 1; i < argc; ++i)
        {
            fixJPEGFile(argv[i]);
        }
    }
    return 0;
}
