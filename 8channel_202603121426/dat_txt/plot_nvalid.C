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

const int kColorMap[8] = {kRed, kBlue, kGreen, kMagenta, kCyan, kBlue+2, kOrange, kPink};
// 函数声明
void processEvent(int eventCounter, std::vector<double> chData[], int &oneToOne, int &manyToMany, 
                 std::vector<std::vector<double>> &oneToOneEvents, 
                 std::vector<std::vector<double>> &manyToManyEvents, 
                 std::vector<std::vector<double>> oneToOneWaveforms[8], 
                 std::vector<std::vector<double>> manyToManyWaveforms[8]);
void plotWaveforms(const char* title, int numEvents, std::vector<std::vector<double>> waveforms[8], int maxPlots);

void plot_nvalid() {
    // 设置文件夹路径
    TString folderPath = "./";
    
    // 获取文件夹中的所有_raw.txt文件
    TSystemDirectory dir(folderPath, folderPath);
    TList *files = dir.GetListOfFiles();
    
    // 统计变量
    int totalEvents = 0;
    int oneToOneEventsCount = 0;
    int manyToManyEventsCount = 0;
    
    // 存储事件数据
    std::vector<std::vector<double>> oneToOneEvents;
    std::vector<std::vector<double>> manyToManyEvents;
    
    // 存储波形数据
    std::vector<std::vector<double>> oneToOneWaveforms[8];
    std::vector<std::vector<double>> manyToManyWaveforms[8];
    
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
                            processEvent(eventCounter, chData, oneToOneEventsCount, manyToManyEventsCount, 
                                        oneToOneEvents, manyToManyEvents, 
                                        oneToOneWaveforms, manyToManyWaveforms);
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
                    processEvent(eventCounter, chData, oneToOneEventsCount, manyToManyEventsCount, 
                                oneToOneEvents, manyToManyEvents, 
                                oneToOneWaveforms, manyToManyWaveforms);
                    totalEvents++;
                }
                
                inFile.close();
            }
        }
    }
    
    // 输出统计结果
    std::cout << "\n=== Statistics ===" << std::endl;
    std::cout << "Total Events: " << totalEvents << std::endl;
    std::cout << "One_to_One: " << oneToOneEventsCount << std::endl;
    std::cout << "Many_to_Many: " << manyToManyEventsCount << std::endl;
    
    // 绘制波形
    plotWaveforms("One_to_One", oneToOneEventsCount, oneToOneWaveforms, 5);//只画五个事件
    plotWaveforms("Many_to_Many", manyToManyEventsCount, manyToManyWaveforms, 5);//只画五个事件
    
    std::cout << "\nWaveform plots generated." << std::endl;
}

void processEvent(int eventCounter, std::vector<double> chData[], int &oneToOne, int &manyToMany, 
                 std::vector<std::vector<double>> &oneToOneEvents, 
                 std::vector<std::vector<double>> &manyToManyEvents, 
                 std::vector<std::vector<double>> oneToOneWaveforms[8], 
                 std::vector<std::vector<double>> manyToManyWaveforms[8]) {
    double amplitudes[8] = {0};
    int xValidCount = 0;
    int yValidCount = 0;
    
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
                } else {
                    yValidCount++;
                }
            }
        }
    }
    
    // 统计有效幅度的数量并保存波形数据
    if (xValidCount == 1 && yValidCount == 1) {
        // 一对一
        oneToOne++;
        oneToOneEvents.push_back(std::vector<double>(amplitudes, amplitudes + 8));
        for (int i = 0; i < 8; i++) {
            oneToOneWaveforms[i].push_back(chData[i]);
        }
    } else if ((xValidCount >= 1 && yValidCount >= 1) && !(xValidCount == 1 && yValidCount == 1)) {
        // 多对多（包括1对2, 1对3, 1对4, 2对2, 2对3, 2对4, 3对3, 3对4, 4对4）
        manyToMany++;
        manyToManyEvents.push_back(std::vector<double>(amplitudes, amplitudes + 8));
        for (int i = 0; i < 8; i++) {
            manyToManyWaveforms[i].push_back(chData[i]);
        }
    }
}

void plotWaveforms(const char* title, int numEvents, std::vector<std::vector<double>> waveforms[8], int maxPlots) {
    if (numEvents == 0) {
        std::cout << "No events to plot for " << title << std::endl;
        return;
    }
    
    int plotsToDraw = std::min(numEvents, maxPlots);
    std::cout << "Plotting " << plotsToDraw << " waveforms for " << title << std::endl;
    
    for (int i = 0; i < plotsToDraw; i++) {
        TCanvas *c = new TCanvas(Form("c_%s_%d", title, i), Form("%s - Event %d", title, i), 1200, 800);
        
        TMultiGraph *mg = new TMultiGraph();
        TLegend *leg = new TLegend(0.1, 0.7, 0.3, 0.9);
        
        for (int ch = 0; ch < 8; ch++) {
            if (!waveforms[ch][i].empty()) {
                int nPoints = waveforms[ch][i].size();
                double x[nPoints];
                double y[nPoints];
                
                for (int j = 0; j < nPoints; j++) {
                    x[j] = j;
                    y[j] = waveforms[ch][i][j];
                }
                
                TGraph *g = new TGraph(nPoints, x, y);
                g->SetLineColor(kColorMap[ch]);
                g->SetLineWidth(1);
                mg->Add(g);
                leg->AddEntry(g, Form("CH %d", ch), "l");
            } else {
                std::cout << "Empty waveform for CH " << ch << " in event " << i << std::endl;
            }
        }
        
        mg->Draw("AL");
        mg->SetTitle(Form("%s__Event %d", title, i));
        mg->GetXaxis()->SetTitle("Sample");
        mg->GetYaxis()->SetTitle("Amplitude");
        leg->Draw();
        
        c->SaveAs(Form("%s__event_%d.png", title, i));
        delete c;
        delete mg;
        delete leg;
    }
}
