#include <TFile.h>
#include <TTree.h>
#include <TString.h>
#include <TSystem.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

// 函数声明
void processEvent(int eventCounter, std::vector<double> chData[], 
                 int &oneToOne, int &manyToMany, 
                 std::vector<double> &ch0Amp, std::vector<double> &ch1Amp, std::vector<double> &ch2Amp, std::vector<double> &ch3Amp,
                 std::vector<double> &ch4Amp, std::vector<double> &ch5Amp, std::vector<double> &ch6Amp, std::vector<double> &ch7Amp,
                 std::vector<std::pair<int, int>> &oneToOnePairs);
void saveAmplitudes(const char* filename, const std::vector<double> &amplitudes);
void saveOneToOnePairs(const char* filename, const std::vector<std::pair<int, int>> &pairs);

void wave_analysis() {
    // 设置文件夹路径
    TString folderPath = "./";
    
    // 获取文件夹中的所有_raw.txt文件
    TSystemDirectory dir(folderPath, folderPath);
    TList *files = dir.GetListOfFiles();
    
    // 统计变量
    int totalEvents = 0;
    int oneToOneEvents = 0;
    int manyToManyEvents = 0;
    
    // 存储8个通道的幅度数组
    std::vector<double> ch0Amplitudes;
    std::vector<double> ch1Amplitudes;
    std::vector<double> ch2Amplitudes;
    std::vector<double> ch3Amplitudes;
    std::vector<double> ch4Amplitudes;
    std::vector<double> ch5Amplitudes;
    std::vector<double> ch6Amplitudes;
    std::vector<double> ch7Amplitudes;
    
    // 存储一对一事件的通道对
    std::vector<std::pair<int, int>> oneToOnePairs;
    
    if (files) {
        TSystemFile *file;
        TString fileName;
        TIter next(files);
        
        while ((file = (TSystemFile*)next())) {
            fileName = file->GetName();
            if (!file->IsDirectory() && fileName.EndsWith("_raw.txt")) {
                TString fullPath = folderPath + "/" + fileName;
                std::cout << "Processing file: " << fullPath << std::endl;
                
                // 打开文件
                std::ifstream inFile(fullPath.Data());
                if (!inFile.is_open()) {
                    std::cerr << "Error opening file: " << fullPath << std::endl;
                    continue;
                }
                
                std::string line;
                int eventCounter = -1;
                int currentCH = -1;
                bool readData = false;
                std::vector<double> chData[8];
                
                while (std::getline(inFile, line)) {
                    // 查找EventCounter
                    if (line.find("EventCounter:") != std::string::npos) {
                        // 处理上一个事件的数据
                        if (eventCounter != -1) {
                            processEvent(eventCounter, chData, 
                                        oneToOneEvents, manyToManyEvents, 
                                        ch0Amplitudes, ch1Amplitudes, ch2Amplitudes, ch3Amplitudes,
                                        ch4Amplitudes, ch5Amplitudes, ch6Amplitudes, ch7Amplitudes,
                                        oneToOnePairs);
                            totalEvents++;
                        }
                        
                        // 解析EventCounter值
                        std::istringstream iss(line);
                        std::string dummy;
                        iss >> dummy >> eventCounter;
                        
                        // 重置通道数据
                        for (int i = 0; i < 8; i++) {
                            chData[i].clear();
                        }
                    }
                    
                    // 查找CH标记
                    if (line.find("CH:") != std::string::npos) {
                        std::istringstream iss(line);
                        std::string dummy;
                        iss >> dummy >> currentCH;
                        readData = false;
                    }
                    
                    // 查找N. Samples: 1024
                    if (line.find("N. Samples: 1024") != std::string::npos) {
                        readData = true;
                        continue;
                    }
                    
                    // 读取数据行
                    if (readData && currentCH >= 0 && currentCH < 8) {
                        std::istringstream iss(line);
                        double value;
                        while (iss >> value) {
                            chData[currentCH].push_back(value);
                        }
                        readData = false;
                    }
                }
                
                // 处理最后一个事件
                if (eventCounter != -1) {
                    processEvent(eventCounter, chData, 
                                oneToOneEvents, manyToManyEvents, 
                                ch0Amplitudes, ch1Amplitudes, ch2Amplitudes, ch3Amplitudes,
                                ch4Amplitudes, ch5Amplitudes, ch6Amplitudes, ch7Amplitudes,
                                oneToOnePairs);
                    totalEvents++;
                }
                
                inFile.close();
            }
        }
    }
    
    // 输出统计结果
    std::cout << "\n=== Statistics ===" << std::endl;
    std::cout << "Total Events: " << totalEvents << std::endl;
    std::cout << "One-to-One: " << oneToOneEvents << std::endl;
    std::cout << "Many-to-Many: " << manyToManyEvents << std::endl;
    
    // 输出每个通道的幅度数组大小
    std::cout << "\n=== Amplitude Arrays ===" << std::endl;
    std::cout << "CH0 Amplitudes: " << ch0Amplitudes.size() << " entries" << std::endl;
    std::cout << "CH1 Amplitudes: " << ch1Amplitudes.size() << " entries" << std::endl;
    std::cout << "CH2 Amplitudes: " << ch2Amplitudes.size() << " entries" << std::endl;
    std::cout << "CH3 Amplitudes: " << ch3Amplitudes.size() << " entries" << std::endl;
    std::cout << "CH4 Amplitudes: " << ch4Amplitudes.size() << " entries" << std::endl;
    std::cout << "CH5 Amplitudes: " << ch5Amplitudes.size() << " entries" << std::endl;
    std::cout << "CH6 Amplitudes: " << ch6Amplitudes.size() << " entries" << std::endl;
    std::cout << "CH7 Amplitudes: " << ch7Amplitudes.size() << " entries" << std::endl;
    
    // 保存幅度数组到文件
    saveAmplitudes("ch0_amplitudes.txt", ch0Amplitudes);
    saveAmplitudes("ch1_amplitudes.txt", ch1Amplitudes);
    saveAmplitudes("ch2_amplitudes.txt", ch2Amplitudes);
    saveAmplitudes("ch3_amplitudes.txt", ch3Amplitudes);
    saveAmplitudes("ch4_amplitudes.txt", ch4Amplitudes);
    saveAmplitudes("ch5_amplitudes.txt", ch5Amplitudes);
    saveAmplitudes("ch6_amplitudes.txt", ch6Amplitudes);
    saveAmplitudes("ch7_amplitudes.txt", ch7Amplitudes);
    
    // 保存一对一事件的通道对到文件
    saveOneToOnePairs("one_to_one_pairs.txt", oneToOnePairs);
    
    std::cout << "\nAmplitude arrays saved to files." << std::endl;
    std::cout << "One-to-one pairs saved to one_to_one_pairs.txt" << std::endl;
}

void processEvent(int eventCounter, std::vector<double> chData[], 
                 int &oneToOne, int &manyToMany, 
                 std::vector<double> &ch0Amp, std::vector<double> &ch1Amp, std::vector<double> &ch2Amp, std::vector<double> &ch3Amp,
                 std::vector<double> &ch4Amp, std::vector<double> &ch5Amp, std::vector<double> &ch6Amp, std::vector<double> &ch7Amp,
                 std::vector<std::pair<int, int>> &oneToOnePairs) {
    double amplitudes[8] = {0};
    int xValidCount = 0;
    int yValidCount = 0;
    int xValidChannel = -1;
    int yValidChannel = -1;
    
    // 计算每个通道的最大值（取反再取最大）
    for (int i = 0; i < 8; i++) {
        if (!chData[i].empty()) {
            double maxValue = 0;
            for (double value : chData[i]) {
                double invertedValue = -value;
                if (invertedValue > maxValue) {
                    maxValue = invertedValue;
                }
            }
            amplitudes[i] = maxValue;
            
            // 检查是否超过30
            if (maxValue > 30) {
                if (i < 4) {
                    xValidCount++;
                    xValidChannel = i;
                } else {
                    yValidCount++;
                    yValidChannel = i;
                }
                // 保存到对应通道的幅度数组
                switch (i) {
                    case 0: ch0Amp.push_back(maxValue); break;
                    case 1: ch1Amp.push_back(maxValue); break;
                    case 2: ch2Amp.push_back(maxValue); break;
                    case 3: ch3Amp.push_back(maxValue); break;
                    case 4: ch4Amp.push_back(maxValue); break;
                    case 5: ch5Amp.push_back(maxValue); break;
                    case 6: ch6Amp.push_back(maxValue); break;
                    case 7: ch7Amp.push_back(maxValue); break;
                }
            }
        }
    }
    
    // 统计有效幅度的比例
    if (xValidCount == 1 && yValidCount == 1) {
        // 一对一
        oneToOne++;
        // 记录通道对
        oneToOnePairs.push_back(std::make_pair(xValidChannel, yValidChannel));
    } else if ((xValidCount >= 1 && yValidCount >= 1) && !(xValidCount == 1 && yValidCount == 1)) {
        // 多对多（包括1对2, 1对3, 1对4, 2对2, 2对3, 2对4, 3对3, 3对4, 4对4）
        manyToMany++;
    }
}

void saveAmplitudes(const char* filename, const std::vector<double> &amplitudes) {
    std::ofstream outFile(filename);
    if (outFile.is_open()) {
        for (double amp : amplitudes) {
            outFile << amp << std::endl;
        }
        outFile.close();
    }
}

void saveOneToOnePairs(const char* filename, const std::vector<std::pair<int, int>> &pairs) {
    std::ofstream outFile(filename);
    if (outFile.is_open()) {
        for (const auto &pair : pairs) {
            outFile << pair.first << " " << pair.second << std::endl;
        }
        outFile.close();
    }
}
