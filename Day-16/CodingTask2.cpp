#include <iostream>
using namespace std;
class Computer{
    public:
    string CPU;
    string RAM;
    string GPU;
    string SSD;
};
class ComputerBuilder{
    private:
    Computer c1;
    public:
    ComputerBuilder& setCPU(string cpu){
        c1.CPU=cpu;
        return* this;
    }
    ComputerBuilder& setRAM(string ram){
        c1.RAM=ram;
        return* this;
    }
    ComputerBuilder& setGPU(string gpu){
        c1.GPU=gpu;
        return* this;
    }
    ComputerBuilder& setSSD(string ssd){
        c1.SSD=ssd;
        return* this;
    }
    Computer build(){
        return c1;
    }
};
int main() {
    Computer c1 = ComputerBuilder().setCPU("Ryzen5 5500U").setGPU("RTX 5090").setRAM("32GB").setSSD("NVME 512GB").build();
    return 0;
}