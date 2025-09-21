//  Description:
//  This program demonstrates fundamental C++ concepts by generating
//  and displaying color histograms from a randomly generated image.
//
//  Created by: Jovhems Jean-Baptiste on 9/21/25

#include <iostream>
#include <vector>
#include <cassert>

using u32 = uint32_t;
using u8  = uint8_t;

static u32 SEED = 123456789u;

inline void setSeed(u32 s){ SEED = (s ? s : 1u); }
inline u32 myRandom(){ SEED = 1103515245u * SEED + 12345u; return SEED & 0x7fffffffu; }
inline u8  randomByte(){ return static_cast<u8>(myRandom() >> 23); }

inline u8 getRed(u32 c){   return static_cast<u8>((c >> 16) & 0xFFu); }
inline u8 getGreen(u32 c){ return static_cast<u8>((c >> 8)  & 0xFFu); }
inline u8 getBlue(u32 c){  return static_cast<u8>( c        & 0xFFu); }

inline u32 makeRandomColor(){
    u8 r = randomByte(), g = randomByte(), b = randomByte();
    return (static_cast<u32>(r) << 16) | (static_cast<u32>(g) << 8) | static_cast<u32>(b);
}

void fillWithRandomColors(std::vector<std::vector<u32>>& image){
    for (size_t i = 0; i < image.size(); ++i)
        for (size_t j = 0; j < image[i].size(); ++j)
            image[i][j] = makeRandomColor();
}

void makeHistogram(const std::vector<std::vector<u32>>& image, char channel, std::array<int,256>& hist){
    hist.fill(0);
    for (size_t i = 0; i < image.size(); ++i){
        for (size_t j = 0; j < image[i].size(); ++j){
            u8 v;
            switch(channel){
                case 'R': v = getRed(image[i][j]);   break;
                case 'G': v = getGreen(image[i][j]); break;
                default : v = getBlue(image[i][j]);  break;
            }
            ++hist[v];
        }
    }
}

// Custom histogram printer: head + omitted + tail
void printHistogram(const std::array<int,256>& hist, const std::string& title){
    std::cout << "\n--- " << title << " ---\n";

    const int MAX_BAR = 24;  // scale of bars
    int maxCount = 0;
    for (int c : hist) if (c > maxCount) maxCount = c;

    auto printBin = [&](int i){
        std::cout << i << ": ";
        int bar = (maxCount == 0) ? 0 : (hist[i] * MAX_BAR) / maxCount;
        for (int k = 0; k < bar; ++k) std::cout << '#';
        std::cout << " (" << hist[i] << ")\n";
    };

    // print first 26 bins
    for (int i = 0; i <= 25; ++i) printBin(i);

    // indicate skipped middle
    std::cout << "\n   Lines omitted\n\n";

    // print last 12 bins
    for (int i = 244; i <= 255; ++i) printBin(i);
}

int main(){
    const int ROWS = 100, COLS = 100;

    std::vector<std::vector<u32>> image(ROWS, std::vector<u32>(COLS));
    fillWithRandomColors(image);

    std::array<int,256> rHist, gHist, bHist;
    makeHistogram(image, 'R', rHist);
    makeHistogram(image, 'G', gHist);
    makeHistogram(image, 'B', bHist);

    const int totalPixels = ROWS * COLS;
    auto sum256 = [](const std::array<int,256>& h){ long s=0; for(int v: h) s+=v; return s; };
    assert(sum256(rHist) == totalPixels);
    assert(sum256(gHist) == totalPixels);
    assert(sum256(bHist) == totalPixels);

    printHistogram(rHist, "Red Channel Histogram");
    printHistogram(gHist, "Green Channel Histogram");
    printHistogram(bHist, "Blue Channel Histogram");

    return 0;
}
