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
    // 读取8个通道的幅度数据
    std::vector<double> ch0Data, ch1Data, ch2Data, ch3Data, ch4Data, ch5Data, ch6Data, ch7Data;
    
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
    
    // 读取CH4数据
    std::ifstream file4("ch4_amplitudes.txt");
    while (file4 >> value) {
        ch4Data.push_back(value);
    }
    file4.close();
    
    // 读取CH5数据
    std::ifstream file5("ch5_amplitudes.txt");
    while (file5 >> value) {
        ch5Data.push_back(value);
    }
    file5.close();
    
    // 读取CH6数据
    std::ifstream file6("ch6_amplitudes.txt");
    while (file6 >> value) {
        ch6Data.push_back(value);
    }
    file6.close();
    
    // 读取CH7数据
    std::ifstream file7("ch7_amplitudes.txt");
    while (file7 >> value) {
        ch7Data.push_back(value);
    }
    file7.close();
    
    std::cout << "CH0: " << ch0Data.size() << " entries" << std::endl;
    std::cout << "CH1: " << ch1Data.size() << " entries" << std::endl;
    std::cout << "CH2: " << ch2Data.size() << " entries" << std::endl;
    std::cout << "CH3: " << ch3Data.size() << " entries" << std::endl;
    std::cout << "CH4: " << ch4Data.size() << " entries" << std::endl;
    std::cout << "CH5: " << ch5Data.size() << " entries" << std::endl;
    std::cout << "CH6: " << ch6Data.size() << " entries" << std::endl;
    std::cout << "CH7: " << ch7Data.size() << " entries" << std::endl;
    
    // 创建画布1：8个CH的幅度直方图
    TCanvas *c1 = new TCanvas("c1", "Amplitude Histograms", 1600, 800);
    c1->Divide(4, 2);
    
    // 创建8个直方图
    TH1F *hCh0 = new TH1F("hCh0", "CH0 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    TH1F *hCh1 = new TH1F("hCh1", "CH1 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    TH1F *hCh2 = new TH1F("hCh2", "CH2 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    TH1F *hCh3 = new TH1F("hCh3", "CH3 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    TH1F *hCh4 = new TH1F("hCh4", "CH4 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    TH1F *hCh5 = new TH1F("hCh5", "CH5 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    TH1F *hCh6 = new TH1F("hCh6", "CH6 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    TH1F *hCh7 = new TH1F("hCh7", "CH7 Amplitude Distribution;Amplitude;Counts", 100, 30, 100);
    
    // 填充数据
    for (double amp : ch0Data) hCh0->Fill(amp);
    for (double amp : ch1Data) hCh1->Fill(amp);
    for (double amp : ch2Data) hCh2->Fill(amp);
    for (double amp : ch3Data) hCh3->Fill(amp);
    for (double amp : ch4Data) hCh4->Fill(amp);
    for (double amp : ch5Data) hCh5->Fill(amp);
    for (double amp : ch6Data) hCh6->Fill(amp);
    for (double amp : ch7Data) hCh7->Fill(amp);
    
    // 设置颜色（只保留线条颜色，不填充）
    hCh0->SetLineColor(kRed);
    hCh0->SetLineWidth(2);
    hCh1->SetLineColor(kBlue);
    hCh1->SetLineWidth(2);
    hCh2->SetLineColor(kGreen);
    hCh2->SetLineWidth(2);
    hCh3->SetLineColor(kMagenta);
    hCh3->SetLineWidth(2);
    hCh4->SetLineColor(kCyan);
    hCh4->SetLineWidth(2);
    hCh5->SetLineColor(kBlue+2);
    hCh5->SetLineWidth(2);
    hCh6->SetLineColor(kOrange);
    hCh6->SetLineWidth(2);
    hCh7->SetLineColor(kPink);
    hCh7->SetLineWidth(2);
    
    // 绘制8个直方图
    c1->cd(1);
    hCh0->Draw();
    
    c1->cd(2);
    hCh1->Draw();
    
    c1->cd(3);
    hCh2->Draw();
    
    c1->cd(4);
    hCh3->Draw();
    
    c1->cd(5);
    hCh4->Draw();
    
    c1->cd(6);
    hCh5->Draw();
    
    c1->cd(7);
    hCh6->Draw();
    
    c1->cd(8);
    hCh7->Draw();
    
    
    // 创建画布2：8通道的计数直方图
    TCanvas *c2 = new TCanvas("c2", "Channel Count Histogram", 1200, 600);
    
    // 创建计数直方图
    TH1F *hCount = new TH1F("hCount", "Channel Event Count;Channel;Counts", 8, -0.5, 7.5);
    hCount->GetXaxis()->SetBinLabel(1, "CH0");
    hCount->GetXaxis()->SetBinLabel(2, "CH1");
    hCount->GetXaxis()->SetBinLabel(3, "CH2");
    hCount->GetXaxis()->SetBinLabel(4, "CH3");
    hCount->GetXaxis()->SetBinLabel(5, "CH4");
    hCount->GetXaxis()->SetBinLabel(6, "CH5");
    hCount->GetXaxis()->SetBinLabel(7, "CH6");
    hCount->GetXaxis()->SetBinLabel(8, "CH7");
    
    // 填充计数
    hCount->SetBinContent(1, ch0Data.size());
    hCount->SetBinContent(2, ch1Data.size());
    hCount->SetBinContent(3, ch2Data.size());
    hCount->SetBinContent(4, ch3Data.size());
    hCount->SetBinContent(5, ch4Data.size());
    hCount->SetBinContent(6, ch5Data.size());
    hCount->SetBinContent(7, ch6Data.size());
    hCount->SetBinContent(8, ch7Data.size());
    
    // 设置样式（不填充，只保留线条）
    hCount->SetFillStyle(0);
    hCount->SetLineColor(kBlack);
    hCount->SetLineWidth(2);
    
    // 绘制
    hCount->Draw("hist");
    
    // 在柱子上显示数值
    for (int i = 1; i <= 8; i++) {
        double count = hCount->GetBinContent(i);
        TText *text = new TText(hCount->GetBinCenter(i), count + 10, Form("%.0f", count));
        text->SetTextAlign(22);
        text->SetTextSize(0.03);
        text->Draw();
    }
    
    
    // 创建画布3：8个CH幅度叠加直方图
    TCanvas *c3 = new TCanvas("c3", "All Channels Amplitude Overlay", 1000, 600);
    
    // 找到最大计数以设置Y轴范围
    double maxCount = 0;
    for (int i = 1; i <= 100; i++) {
        maxCount = std::max(maxCount, hCh0->GetBinContent(i));
        maxCount = std::max(maxCount, hCh1->GetBinContent(i));
        maxCount = std::max(maxCount, hCh2->GetBinContent(i));
        maxCount = std::max(maxCount, hCh3->GetBinContent(i));
        maxCount = std::max(maxCount, hCh4->GetBinContent(i));
        maxCount = std::max(maxCount, hCh5->GetBinContent(i));
        maxCount = std::max(maxCount, hCh6->GetBinContent(i));
        maxCount = std::max(maxCount, hCh7->GetBinContent(i));
    }
    
    hCh0->SetMaximum(maxCount * 1.2);
    hCh0->SetTitle("All Channels Amplitude Distribution;Amplitude;Counts");
    hCh0->Draw();
    hCh1->Draw("same");
    hCh2->Draw("same");
    hCh3->Draw("same");
    hCh4->Draw("same");
    hCh5->Draw("same");
    hCh6->Draw("same");
    hCh7->Draw("same");
    
    // 添加图例
    TLegend *legend = new TLegend(0.7, 0.7, 0.9, 0.9);
    legend->AddEntry(hCh0, "CH0", "l");
    legend->AddEntry(hCh1, "CH1", "l");
    legend->AddEntry(hCh2, "CH2", "l");
    legend->AddEntry(hCh3, "CH3", "l");
    legend->AddEntry(hCh4, "CH4", "l");
    legend->AddEntry(hCh5, "CH5", "l");
    legend->AddEntry(hCh6, "CH6", "l");
    legend->AddEntry(hCh7, "CH7", "l");
    legend->Draw();
    
    
    std::cout << "\nAll histograms generated!" << std::endl;
}
