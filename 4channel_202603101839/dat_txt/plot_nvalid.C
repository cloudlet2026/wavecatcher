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
#include <TCanvas.h>
#include <TGraph.h>
#include <TAxis.h>
#include <TLegend.h>
#include <TMultiGraph.h>

const int kColorMap[4] = {kRed, kBlue, kGreen, kMagenta};
// 函数声明
void processEvent(int eventCounter, std::vector<double> chData[], int &twoValid, int &threeValid, int &fourValid, 
                 std::vector<std::vector<double>> &twoValidEvents, 
                 std::vector<std::vector<double>> &threeValidEvents, 
                 std::vector<std::vector<double>> &fourValidEvents, 
                 std::vector<std::vector<double>> twoValidWaveforms[4], 
                 std::vector<std::vector<double>> threeValidWaveforms[4], 
                 std::vector<std::vector<double>> fourValidWaveforms[4]);
void plotWaveforms(const char* title, int numEvents, std::vector<std::vector<double>> waveforms[4], int maxPlots);

void plot_nvalid() {
    // 设置文件夹路径
    TString folderPath = "./";
    
    // 获取文件夹中的所有_raw.txt文件
    TSystemDirectory dir(folderPath, folderPath);
    TList *files = dir.GetListOfFiles();
    
    // 统计变量
    int totalEvents = 0;
    int twoValidEventsCount = 0;
    int threeValidEventsCount = 0;
    int fourValidEventsCount = 0;
    
    // 存储事件数据
    std::vector<std::vector<double>> twoValidEvents;
    std::vector<std::vector<double>> threeValidEvents;
    std::vector<std::vector<double>> fourValidEvents;
    
    // 存储波形数据
    std::vector<std::vector<double>> twoValidWaveforms[4];
    std::vector<std::vector<double>> threeValidWaveforms[4];
    std::vector<std::vector<double>> fourValidWaveforms[4];
    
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
                            processEvent(eventCounter, chData, twoValidEventsCount, threeValidEventsCount, fourValidEventsCount, 
                                        twoValidEvents, threeValidEvents, fourValidEvents, 
                                        twoValidWaveforms, threeValidWaveforms, fourValidWaveforms);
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
                    processEvent(eventCounter, chData, twoValidEventsCount, threeValidEventsCount, fourValidEventsCount, 
                                twoValidEvents, threeValidEvents, fourValidEvents, 
                                twoValidWaveforms, threeValidWaveforms, fourValidWaveforms);
                    totalEvents++;
                }
                
                inFile.close();
            }
        }
    }
    
    // 输出统计结果
    std::cout << "\n=== Statistics ===" << std::endl;
    std::cout << "Total Events: " << totalEvents << std::endl;
    std::cout << "Two Valid Amplitudes: " << twoValidEventsCount << std::endl;
    std::cout << "Three Valid Amplitudes: " << threeValidEventsCount << std::endl;
    std::cout << "Four Valid Amplitudes: " << fourValidEventsCount << std::endl;
    
    // 绘制波形
    plotWaveforms("Two_Valid_Amplitudes", twoValidEventsCount, twoValidWaveforms, 5);//只画五个事件
    plotWaveforms("Three_Valid_Amplitudes", threeValidEventsCount, threeValidWaveforms, threeValidEventsCount);
    plotWaveforms("Four_Valid_Amplitudes", fourValidEventsCount, fourValidWaveforms, fourValidEventsCount);
    
    std::cout << "\nWaveform plots generated." << std::endl;
}

void processEvent(int eventCounter, std::vector<double> chData[], int &twoValid, int &threeValid, int &fourValid, 
                 std::vector<std::vector<double>> &twoValidEvents, 
                 std::vector<std::vector<double>> &threeValidEvents, 
                 std::vector<std::vector<double>> &fourValidEvents, 
                 std::vector<std::vector<double>> twoValidWaveforms[4], 
                 std::vector<std::vector<double>> threeValidWaveforms[4], 
                 std::vector<std::vector<double>> fourValidWaveforms[4]) {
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
            }
        }
    }
    
    // 统计有效幅度的数量并保存波形数据
    switch (validCount) {
        case 2:
            twoValid++;
            twoValidEvents.push_back(std::vector<double>(amplitudes, amplitudes + 4));
            for (int i = 0; i < 4; i++) {
                twoValidWaveforms[i].push_back(chData[i]);
            }
            break;
        case 3:
            threeValid++;
            threeValidEvents.push_back(std::vector<double>(amplitudes, amplitudes + 4));
            for (int i = 0; i < 4; i++) {
                threeValidWaveforms[i].push_back(chData[i]);
            }
            break;
        case 4:
            fourValid++;
            fourValidEvents.push_back(std::vector<double>(amplitudes, amplitudes + 4));
            for (int i = 0; i < 4; i++) {
                fourValidWaveforms[i].push_back(chData[i]);
            }
            break;
    }
}

void plotWaveforms(const char* title, int numEvents, std::vector<std::vector<double>> waveforms[4], int maxPlots) {
    if (numEvents == 0) {
        std::cout << "No events to plot for " << title << std::endl;
        return;
    }
    
    int plotsToDraw = std::min(numEvents, maxPlots);
    std::cout << "Plotting " << plotsToDraw << " waveforms for " << title << std::endl;
    
    for (int i = 0; i < plotsToDraw; i++) {
        TCanvas *c = new TCanvas(Form("c_%s_%d", title, i), Form("%s - Event %d", title, i), 800, 600);
        c->Divide(2, 2);
        
        for (int ch = 0; ch < 4; ch++) {
            c->cd(ch + 1);
            
            if (!waveforms[ch][i].empty()) {
                int nPoints = waveforms[ch][i].size();
                double x[nPoints];
                double y[nPoints];
                
                for (int j = 0; j < nPoints; j++) {
                    x[j] = j;
                    y[j] = waveforms[ch][i][j];
                }
                
                TGraph *g = new TGraph(nPoints, x, y);
                g->SetTitle(Form("CH %d", ch));
                g->GetXaxis()->SetTitle("Sample");
                g->GetYaxis()->SetTitle("Amplitude");
                g->SetLineColor(kColorMap[ch]);
                g->Draw("AL");
            } else {
                std::cout << "Empty waveform for CH " << ch << " in event " << i << std::endl;
            }
        }
        
        c->SaveAs(Form("%s__event_%d.png", title, i));
        delete c;
    }
}
