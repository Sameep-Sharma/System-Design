#include<bits/stdc++.h>
using namespace std;

//Subsystems
class PowerSupply {
public:
    void providePower() {
        cout << "Power supply is providing power." << endl;
    }
};

class CoolingSystem{
public:
    void cool() {
        cout << "Cooling system is cooling the components." << endl;
    }
};

class CPU {   
public:
    void execute() {
        cout << "CPU is executing instructions." << endl;
    }
};

class Memory {
  public:
    void load() {
        cout << "Memory is loading data." << endl;
    }
};

class HardDrive {
  public:
    void read() {
        cout << "Hard drive is reading data." << endl;
    }
  };

class OperatingSystem {
  public:
    void boot() {
        cout << "Operating system is booting up." << endl;
    }
};

class BIOS {
  public:
    void initialize() {
        cout << "BIOS is initializing the system." << endl;
    }
};

//Facade
class ComputerFacade{
private:
    PowerSupply powerSupply;
    CoolingSystem coolingSystem;
    CPU cpu;
    Memory memory;
    HardDrive hardDrive;
    OperatingSystem os;
    BIOS bios;

public:
    void startComputer() {
        powerSupply.providePower();
        coolingSystem.cool();
        bios.initialize();
        memory.load();
        hardDrive.read();
        cpu.execute();
        os.boot();
    }   
};

//Client code
int main() {
    ComputerFacade computer;
    computer.startComputer();
    return 0;
}

