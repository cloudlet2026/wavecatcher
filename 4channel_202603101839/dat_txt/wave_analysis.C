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
void processEvent(int eventCounter, std::vector<double> chData[], int &twoValid, int &threeValid, int &fourValid, 
                 std::vector<double> &ch0Amp, std::vector<double> &ch1Amp, std::vector<double> &ch2Amp, std::vector<double> &ch3Amp);
void saveAmplitudes(const char* filename, const std::vector<double> &amplitudes);

void wave_analysis() {
    // 设置文件夹路径
    TString folderPath = "./";
    
    // 获取文件夹中的所有_raw.txt文件
    TSystemDirectory dir(folderPath, folderPath);
    TList *files = dir.GetListOfFiles();
    
    // 统计变量
    int totalEvents = 0;
    int twoValidEvents = 0;
    int threeValidEvents = 0;
    int fourValidEvents = 0;
    
    // 存储4个通道的幅度数组
    std::vector<double> ch0Amplitudes;
    std::vector<double> ch1Amplitudes;
    std::vector<double> ch2Amplitudes;
    std::vector<double> ch3Amplitudes;
    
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
                std::vector<double> chData[4];
                
                while (std::getline(inFile, line)) {
                    // 查找EventCounter
                    if (line.find("EventCounter:") != std::string::npos) {
                        // 处理上一个事件的数据
                        if (eventCounter != -1) {
                            processEvent(eventCounter, chData, twoValidEvents, threeValidEvents, fourValidEvents, 
                                        ch0Amplitudes, ch1Amplitudes, ch2Amplitudes, ch3Amplitudes);
                            totalEvents++;
                        }
                        
                        // 解析EventCounter值
                        std::istringstream iss(line);
                        std::string dummy;
                        iss >> dummy >> eventCounter;
                        
                        // 重置通道数据
                        for (int i = 0; i < 4; i++) {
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
                    if (readData && currentCH >= 0 && currentCH < 4) {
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
                    processEvent(eventCounter, chData, twoValidEvents, threeValidEvents, fourValidEvents, 
                                ch0Amplitudes, ch1Amplitudes, ch2Amplitudes, ch3Amplitudes);
                    totalEvents++;
                }
                
                inFile.close();
            }
        }
    }
    
    // 输出统计结果
    std::cout << "\n=== Statistics ===" << std::endl;
    std::cout << "Total Events: " << totalEvents << std::endl;
    std::cout << "Two Valid Amplitudes: " << twoValidEvents << std::endl;
    std::cout << "Three Valid Amplitudes: " << threeValidEvents << std::endl;
    std::cout << "Four Valid Amplitudes: " << fourValidEvents << std::endl;
    
    // 输出每个通道的幅度数组大小
    std::cout << "\n=== Amplitude Arrays ===" << std::endl;
    std::cout << "CH0 Amplitudes: " << ch0Amplitudes.size() << " entries" << std::endl;
    std::cout << "CH1 Amplitudes: " << ch1Amplitudes.size() << " entries" << std::endl;
    std::cout << "CH2 Amplitudes: " << ch2Amplitudes.size() << " entries" << std::endl;
    std::cout << "CH3 Amplitudes: " << ch3Amplitudes.size() << " entries" << std::endl;
    
    // 保存幅度数组到文件
    saveAmplitudes("ch0_amplitudes.txt", ch0Amplitudes);
    saveAmplitudes("ch1_amplitudes.txt", ch1Amplitudes);
    saveAmplitudes("ch2_amplitudes.txt", ch2Amplitudes);
    saveAmplitudes("ch3_amplitudes.txt", ch3Amplitudes);
    
    std::cout << "\nAmplitude arrays saved to files." << std::endl;
}

void processEvent(int eventCounter, std::vector<double> chData[], int &twoValid, int &threeValid, int &fourValid, 
                 std::vector<double> &ch0Amp, std::vector<double> &ch1Amp, std::vector<double> &ch2Amp, std::vector<double> &ch3Amp) {
    double amplitudes[4] = {0};
    int validCount = 0;
    
    // 计算每个通道的最大值（取反再取最大）
    for (int i = 0; i < 4; i++) {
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
                validCount++;
                // 保存到对应通道的幅度数组
                switch (i) {
                    case 0: ch0Amp.push_back(maxValue); break;
                    case 1: ch1Amp.push_back(maxValue); break;
                    case 2: ch2Amp.push_back(maxValue); break;
                    case 3: ch3Amp.push_back(maxValue); break;
                }
            }
        }
    }
    
    // 统计有效幅度的数量
    switch (validCount) {
        case 2: twoValid++;
            break;
        case 3: threeValid++;
            break;
        case 4: fourValid++;
            break;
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
