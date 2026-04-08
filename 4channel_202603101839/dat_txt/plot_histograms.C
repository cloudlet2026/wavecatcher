#include <TFile.h>
#include <TH1F.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TStyle.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

void plot_histograms() {
    
    // 启用统计框显示
    gStyle->SetOptStat(1111);
    // 读取4个通道的幅度数据
    std::vector<double> ch0Data, ch1Data, ch2Data, ch3Data;
    
    // 读取CH0数据
    std::ifstream file0("ch0_amplitudes.txt");
    double value;
    while (file0 >> value) {
        ch0Data.push_back(value);
    }
    file0.close();
    
    // 读取CH1数据
    std::ifstream file1("ch1_amplitudes.txt");
    while (file1 >> value) {
        ch1Data.push_back(value);
    }
    file1.close();
    
    // 读取CH2数据
    std::ifstream file2("ch2_amplitudes.txt");
    while (file2 >> value) {
        ch2Data.push_back(value);
    }
    file2.close();
    
    // 读取CH3数据
    std::ifstream file3("ch3_amplitudes.txt");
    while (file3 >> value) {
        ch3Data.push_back(value);
    }
    file3.close();
    
    std::cout << "CH0: " << ch0Data.size() << " entries" << std::endl;
    std::cout << "CH1: " << ch1Data.size() << " entries" << std::endl;
    std::cout << "CH2: " << ch2Data.size() << " entries" << std::endl;
    std::cout << "CH3: " << ch3Data.size() << " entries" << std::endl;
    
    // 创建画布1：4个CH的幅度直方图
    TCanvas *c1 = new TCanvas("c1", "Amplitude Histograms", 1200, 800);
    c1->Divide(2, 2);
    
    // 创建4个直方图
    TH1F *hCh0 = new TH1F("hCh0", "CH0 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    TH1F *hCh1 = new TH1F("hCh1", "CH1 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    TH1F *hCh2 = new TH1F("hCh2", "CH2 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    TH1F *hCh3 = new TH1F("hCh3", "CH3 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    
    // 填充数据
    for (double amp : ch0Data) hCh0->Fill(amp);
    for (double amp : ch1Data) hCh1->Fill(amp);
    for (double amp : ch2Data) hCh2->Fill(amp);
    for (double amp : ch3Data) hCh3->Fill(amp);
    
    // 设置颜色（只保留线条颜色，不填充）
    hCh0->SetLineColor(kRed);
    hCh0->SetLineWidth(2);
    hCh1->SetLineColor(kBlue);
    hCh1->SetLineWidth(2);
    hCh2->SetLineColor(kGreen);
    hCh2->SetLineWidth(2);
    hCh3->SetLineColor(kMagenta);
    hCh3->SetLineWidth(2);
    
    // 绘制4个直方图
    c1->cd(1);
    hCh0->Draw();
    
    c1->cd(2);
    hCh1->Draw();
    
    c1->cd(3);
    hCh2->Draw();
    
    c1->cd(4);
    hCh3->Draw();
    
    
    // 创建画布2：4通道的计数直方图
    TCanvas *c2 = new TCanvas("c2", "Channel Count Histogram", 800, 600);
    
    // 创建计数直方图
    TH1F *hCount = new TH1F("hCount", "Channel Event Count;Channel;Counts", 4, -0.5, 3.5);
    hCount->GetXaxis()->SetBinLabel(1, "CH0");
    hCount->GetXaxis()->SetBinLabel(2, "CH1");
    hCount->GetXaxis()->SetBinLabel(3, "CH2");
    hCount->GetXaxis()->SetBinLabel(4, "CH3");
    
    // 填充计数
    hCount->SetBinContent(1, ch0Data.size());
    hCount->SetBinContent(2, ch1Data.size());
    hCount->SetBinContent(3, ch2Data.size());
    hCount->SetBinContent(4, ch3Data.size());
    
    // 设置样式（不填充，只保留线条）
    hCount->SetFillStyle(0);
    hCount->SetLineColor(kBlack);
    hCount->SetLineWidth(2);
    
    // 绘制
    hCount->Draw("hist");
    
    // 在柱子上显示数值
    for (int i = 1; i <= 4; i++) {
        double count = hCount->GetBinContent(i);
        TText *text = new TText(hCount->GetBinCenter(i), count + 10, Form("%.0f", count));
        text->SetTextAlign(22);
        text->SetTextSize(0.04);
        text->Draw();
    }
    
    
    // 创建画布3：4个CH幅度叠加直方图
    TCanvas *c3 = new TCanvas("c3", "All Channels Amplitude Overlay", 1000, 600);
    
    // 找到最大计数以设置Y轴范围
    double maxCount = 0;
    for (int i = 1; i <= 100; i++) {
        maxCount = std::max(maxCount, hCh0->GetBinContent(i));
        maxCount = std::max(maxCount, hCh1->GetBinContent(i));
        maxCount = std::max(maxCount, hCh2->GetBinContent(i));
        maxCount = std::max(maxCount, hCh3->GetBinContent(i));
    }
    
    hCh0->SetMaximum(maxCount * 1.2);
    hCh0->SetTitle("All Channels Amplitude Distribution;Amplitude;Counts");
    hCh0->Draw();
    hCh1->Draw("same");
    hCh2->Draw("same");
    hCh3->Draw("same");
    
    // 添加图例
    TLegend *legend = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend->AddEntry(hCh0, "CH0", "l");
    legend->AddEntry(hCh1, "CH1", "l");
    legend->AddEntry(hCh2, "CH2", "l");
    legend->AddEntry(hCh3, "CH3", "l");
    legend->Draw();
    
    
    std::cout << "\nAll histograms generated!" << std::endl;
}
