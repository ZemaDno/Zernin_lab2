#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>

class Pipe {
public:
    int id;
    std::string name;
    double length;
    int diameter;
    bool underRepair;
    
    Pipe(int id = 0, std::string name = "", double length = 0, 
         int diameter = 0, bool repair = false)
        : id(id), name(name), length(length), 
          diameter(diameter), underRepair(repair) {}
};

class CompressorStation {
public:
    int id;
    std::string name;
    int totalWorkshops;
    int workingWorkshops;
    int stationClass;
    
    CompressorStation(int id = 0, std::string name = "", 
                     int total = 0, int working = 0, int cls = 0)
        : id(id), name(name), totalWorkshops(total), 
          workingWorkshops(working), stationClass(cls) {}
};

int nextPipeId = 1;
int nextStationId = 1;
std::vector<Pipe> pipes;
std::vector<CompressorStation> stations;

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void logAction(const std::string& action) {
    std::ofstream logFile("log.txt", std::ios::app);
    if (logFile.is_open()) {
        logFile << action << std::endl;
    }
    logFile.close();
}

void addPipe() {
    Pipe newPipe;
    newPipe.id = nextPipeId++;
    
    std::cout << "Vvedite nazvanie truby: ";
    std::getline(std::cin, newPipe.name);
    
    std::cout << "Vvedite dlinu truby (km): ";
    while (!(std::cin >> newPipe.length) || newPipe.length <= 0) {
        std::cout << "Nevernyj vvod. Vvedite polozhitelnoe chislo: ";
        clearInputBuffer();
    }
    
    std::cout << "Vvedite diametr truby (mm): ";
    while (!(std::cin >> newPipe.diameter) || newPipe.diameter <= 0) {
        std::cout << "Nevernyj vvod. Vvedite polozhitelnoe chislo: ";
        clearInputBuffer();
    }
    
    newPipe.underRepair = false;
    clearInputBuffer();
    
    pipes.push_back(newPipe);
    logAction("Dobavlena truba ID: " + std::to_string(newPipe.id));
    std::cout << "Truba uspeshno dobavlena! ID: " << newPipe.id << std::endl;
}

void addCompressorStation() {
    CompressorStation newStation;
    newStation.id = nextStationId++;
    
    std::cout << "Vvedite nazvanie kompressornoj stancii: ";
    std::getline(std::cin, newStation.name);
    
    std::cout << "Vvedite obshhee kolichestvo cehov: ";
    while (!(std::cin >> newStation.totalWorkshops) || newStation.totalWorkshops <= 0) {
        std::cout << "Nevernyj vvod. Vvedite polozhitelnoe celoe chislo: ";
        clearInputBuffer();
    }
    
    std::cout << "Vvedite kolichestvo rabotayushhih cehov: ";
    while (!(std::cin >> newStation.workingWorkshops) || newStation.workingWorkshops < 0 || newStation.workingWorkshops > newStation.totalWorkshops) {
        std::cout << "Nevernyj vvod. Vvedite chislo ot 0 do " << newStation.totalWorkshops << ": ";
        clearInputBuffer();
    }
    
    std::cout << "Vvedite klass stancii: ";
    while (!(std::cin >> newStation.stationClass) || newStation.stationClass <= 0) {
        std::cout << "Nevernyj vvod. Vvedite polozhitelnoe celoe chislo: ";
        clearInputBuffer();
    }
    clearInputBuffer();
    
    stations.push_back(newStation);
    logAction("Dobavlena KS ID: " + std::to_string(newStation.id));
    std::cout << "Kompressornaja stancija uspeshno dobavlena! ID: " << newStation.id << std::endl;
}

void displayAllObjects() {
    std::cout << "\n=== TRUBY ===" << std::endl;
    if (pipes.empty()) {
        std::cout << "Net trub." << std::endl;
    } else {
        for (const auto& pipe : pipes) {
            std::cout << "ID: " << pipe.id << ", Nazvanie: " << pipe.name 
                      << ", Dlina: " << pipe.length << " km"
                      << ", Diametr: " << pipe.diameter << " mm"
                      << ", V remonte: " << (pipe.underRepair ? "Da" : "Net") << std::endl;
        }
    }
    
    std::cout << "\n=== KOMPRESSORNYE STANCII ===" << std::endl;
    if (stations.empty()) {
        std::cout << "Net kompressornyh stancij." << std::endl;
    } else {
        for (const auto& station : stations) {
            double percent = (station.totalWorkshops - station.workingWorkshops) * 100.0 / station.totalWorkshops;
            std::cout << "ID: " << station.id << ", Nazvanie: " << station.name
                      << ", Ceha: " << station.workingWorkshops << "/" << station.totalWorkshops
                      << ", Neispolzovano: " << percent << "%"
                      << ", Klass: " << station.stationClass << std::endl;
        }
    }
}

void editPipe() {
    if (pipes.empty()) {
        std::cout << "Net trub dlja redaktirovanija." << std::endl;
        return;
    }
    
    std::cout << "Vvedite ID truby dlja redaktirovanija: ";
    int id;
    std::cin >> id;
    clearInputBuffer();
    
    for (auto& pipe : pipes) {
        if (pipe.id == id) {
            std::cout << "Redaktirovanie truby ID: " << pipe.id << std::endl;
            std::cout << "Tekushee nazvanie: " << pipe.name << std::endl;
            std::cout << "Vvedite novoe nazvanie: ";
            std::getline(std::cin, pipe.name);
            
            std::cout << "Tekushaya dlina: " << pipe.length << " km" << std::endl;
            std::cout << "Vvedite novuyu dlinu (km): ";
            while (!(std::cin >> pipe.length) || pipe.length <= 0) {
                std::cout << "Nevernyj vvod. Vvedite polozhitelnoe chislo: ";
                clearInputBuffer();
            }
            
            std::cout << "Tekushij diametr: " << pipe.diameter << " mm" << std::endl;
            std::cout << "Vvedite novyj diametr (mm): ";
            while (!(std::cin >> pipe.diameter) || pipe.diameter <= 0) {
                std::cout << "Nevernyj vvod. Vvedite polozhitelnoe chislo: ";
                clearInputBuffer();
            }
            
            clearInputBuffer();
            logAction("Otredaktirovana truba ID: " + std::to_string(pipe.id));
            std::cout << "Truba uspeshno otredaktirovana!" << std::endl;
            return;
        }
    }
    std::cout << "Truba s ID " << id << " ne najdena." << std::endl;
}

void editCompressorStation() {
    if (stations.empty()) {
        std::cout << "Net kompressornyh stancij dlja redaktirovanija." << std::endl;
        return;
    }
    
    std::cout << "Vvedite ID kompressornoj stancii dlja redaktirovanija: ";
    int id;
    std::cin >> id;
    clearInputBuffer();
    
    for (auto& station : stations) {
        if (station.id == id) {
            std::cout << "Redaktirovanie KS ID: " << station.id << std::endl;
            
            std::cout << "Tekushee nazvanie: " << station.name << std::endl;
            std::cout << "Vvedite novoe nazvanie: ";
            std::getline(std::cin, station.name);
            
            std::cout << "Tekushee obshhee kolichestvo cehov: " << station.totalWorkshops << std::endl;
            std::cout << "Vvedite novoe obshhee kolichestvo cehov: ";
            while (!(std::cin >> station.totalWorkshops) || station.totalWorkshops <= 0) {
                std::cout << "Nevernyj vvod. Vvedite polozhitelnoe celoe chislo: ";
                clearInputBuffer();
            }
            
            std::cout << "Tekushee kolichestvo rabotayushhih cehov: " << station.workingWorkshops << std::endl;
            std::cout << "Vvedite novoe kolichestvo rabotayushhih cehov: ";
            while (!(std::cin >> station.workingWorkshops) || station.workingWorkshops < 0 || station.workingWorkshops > station.totalWorkshops) {
                std::cout << "Nevernyj vvod. Vvedite chislo ot 0 do " << station.totalWorkshops << ": ";
                clearInputBuffer();
            }
            
            std::cout << "Tekushij klass: " << station.stationClass << std::endl;
            std::cout << "Vvedite novyj klass: ";
            while (!(std::cin >> station.stationClass) || station.stationClass <= 0) {
                std::cout << "Nevernyj vvod. Vvedite polozhitelnoe celoe chislo: ";
                clearInputBuffer();
            }
            
            clearInputBuffer();
            logAction("Otredaktirovana KS ID: " + std::to_string(station.id));
            std::cout << "Kompressornaja stancija uspeshno otredaktirovana!" << std::endl;
            return;
        }
    }
    std::cout << "Kompressornaja stancija s ID " << id << " ne najdena." << std::endl;
}

void deletePipe() {
    if (pipes.empty()) {
        std::cout << "Net trub dlja udalenija." << std::endl;
        return;
    }
    
    std::cout << "Vvedite ID truby dlja udalenija: ";
    int id;
    std::cin >> id;
    clearInputBuffer();
    
    for (auto it = pipes.begin(); it != pipes.end(); ++it) {
        if (it->id == id) {
            pipes.erase(it);
            logAction("Udalena truba ID: " + std::to_string(id));
            std::cout << "Truba uspeshno udalena!" << std::endl;
            return;
        }
    }
    std::cout << "Truba s ID " << id << " ne najdena." << std::endl;
}

void deleteCompressorStation() {
    if (stations.empty()) {
        std::cout << "Net kompressornyh stancij dlja udalenija." << std::endl;
        return;
    }
    
    std::cout << "Vvedite ID kompressornoj stancii dlja udalenija: ";
    int id;
    std::cin >> id;
    clearInputBuffer();
    
    for (auto it = stations.begin(); it != stations.end(); ++it) {
        if (it->id == id) {
            stations.erase(it);
            logAction("Udalena KS ID: " + std::to_string(id));
            std::cout << "Kompressornaja stancija uspeshno udalena!" << std::endl;
            return;
        }
    }
    std::cout << "Kompressornaja stancija s ID " << id << " ne najdena." << std::endl;
}

void searchPipes() {
    if (pipes.empty()) {
        std::cout << "Net trub dlja poiska." << std::endl;
        return;
    }
    
    std::cout << "Poisk trub po:" << std::endl;
    std::cout << "1 - Nazvaniju" << std::endl;
    std::cout << "2 - Statusu remonta" << std::endl;
    std::cout << "Vash vybor: ";
    
    int choice;
    std::cin >> choice;
    clearInputBuffer();
    
    std::vector<Pipe> foundPipes;
    
    if (choice == 1) {
        std::cout << "Vvedite nazvanie dlja poiska: ";
        std::string searchName;
        std::getline(std::cin, searchName);
        
        for (const auto& pipe : pipes) {
            if (pipe.name.find(searchName) != std::string::npos) {
                foundPipes.push_back(pipe);
            }
        }
        logAction("Poisk trub po nazvaniju: " + searchName);
    }
    else if (choice == 2) {
        std::cout << "Poisk trub v remonte (1 - Da, 0 - Net): ";
        bool searchStatus;
        std::cin >> searchStatus;
        clearInputBuffer();
        
        for (const auto& pipe : pipes) {
            if (pipe.underRepair == searchStatus) {
                foundPipes.push_back(pipe);
            }
        }
        logAction("Poisk trub po statusu remonta: " + std::to_string(searchStatus));
    }
    else {
        std::cout << "Nevernyj vybor." << std::endl;
        return;
    }
    
    if (foundPipes.empty()) {
        std::cout << "Truby po zadannym kriterijam ne najdeny." << std::endl;
    } else {
        std::cout << "\nNajdennye truby:" << std::endl;
        for (const auto& pipe : foundPipes) {
            std::cout << "ID: " << pipe.id << ", Nazvanie: " << pipe.name 
                      << ", Dlina: " << pipe.length << " km"
                      << ", Diametr: " << pipe.diameter << " mm"
                      << ", V remonte: " << (pipe.underRepair ? "Da" : "Net") << std::endl;
        }
    }
}

void searchStations() {
    if (stations.empty()) {
        std::cout << "Net kompressornyh stancij dlja poiska." << std::endl;
        return;
    }
    
    std::cout << "Poisk KS po:" << std::endl;
    std::cout << "1 - Nazvaniju" << std::endl;
    std::cout << "2 - Procentu neispolzovannyh cehov" << std::endl;
    std::cout << "Vash vybor: ";
    
    int choice;
    std::cin >> choice;
    clearInputBuffer();
    
    std::vector<CompressorStation> foundStations;
    
    if (choice == 1) {
        std::cout << "Vvedite nazvanie dlja poiska: ";
        std::string searchName;
        std::getline(std::cin, searchName);
        
        for (const auto& station : stations) {
            if (station.name.find(searchName) != std::string::npos) {
                foundStations.push_back(station);
            }
        }
        logAction("Poisk KS po nazvaniju: " + searchName);
    }
    else if (choice == 2) {
        std::cout << "Vvedite minimalnyj procent neispolzovannyh cehov: ";
        double minPercent;
        std::cin >> minPercent;
        clearInputBuffer();
        
        for (const auto& station : stations) {
            double percent = (station.totalWorkshops - station.workingWorkshops) * 100.0 / station.totalWorkshops;
            if (percent >= minPercent) {
                foundStations.push_back(station);
            }
        }
        logAction("Poisk KS po procentu neispolzovannyh cehov: " + std::to_string(minPercent));
    }
    else {
        std::cout << "Nevernyj vybor." << std::endl;
        return;
    }
    
    if (foundStations.empty()) {
        std::cout << "KS po zadannym kriterijam ne najdeny." << std::endl;
    } else {
        std::cout << "\nNajdennye KS:" << std::endl;
        for (const auto& station : foundStations) {
            double percent = (station.totalWorkshops - station.workingWorkshops) * 100.0 / station.totalWorkshops;
            std::cout << "ID: " << station.id << ", Nazvanie: " << station.name
                      << ", Ceha: " << station.workingWorkshops << "/" << station.totalWorkshops
                      << ", Neispolzovano: " << percent << "%"
                      << ", Klass: " << station.stationClass << std::endl;
        }
    }
}

void batchEditPipes() {
    if (pipes.empty()) {
        std::cout << "Net trub dlja paketnogo redaktirovanija." << std::endl;
        return;
    }
    
    std::cout << "Paketnoe redaktirovanie trub:" << std::endl;
    std::cout << "Vyberite truby po:" << std::endl;
    std::cout << "1 - Statusu remonta" << std::endl;
    std::cout << "2 - Vvesti ID vruchnuju" << std::endl;
    std::cout << "Vash vybor: ";
    
    int choice;
    std::cin >> choice;
    clearInputBuffer();
    
    std::vector<int> pipeIds;
    
    if (choice == 1) {
        std::cout << "Vyberite status (1 - v remonte, 0 - ne v remonte): ";
        bool status;
        std::cin >> status;
        clearInputBuffer();
        
        for (const auto& pipe : pipes) {
            if (pipe.underRepair == status) {
                pipeIds.push_back(pipe.id);
            }
        }
        logAction("Paketnoe redaktirovanie trub so statusom: " + std::to_string(status));
    }
    else if (choice == 2) {
        std::cout << "Vvedite ID trub cherez probel (0 dlja zavershenija): ";
        int id;
        while (std::cin >> id && id != 0) {
            pipeIds.push_back(id);
        }
        clearInputBuffer();
        logAction("Paketnoe redaktirovanie trub po ID");
    }
    else {
        std::cout << "Nevernyj vybor." << std::endl;
        return;
    }
    
    if (pipeIds.empty()) {
        std::cout << "Net trub dlja redaktirovanija." << std::endl;
        return;
    }
    
    std::cout << "Chto izmenit?" << std::endl;
    std::cout << "1 - Status remonta" << std::endl;
    std::cout << "2 - Udalenie" << std::endl;
    std::cout << "Vash vybor: ";
    
    std::cin >> choice;
    clearInputBuffer();
    
    if (choice == 1) {
        std::cout << "Novyj status remonta (1 - v remonte, 0 - ne v remonte): ";
        bool newStatus;
        std::cin >> newStatus;
        clearInputBuffer();
        
        int count = 0;
        for (auto& pipe : pipes) {
            if (std::find(pipeIds.begin(), pipeIds.end(), pipe.id) != pipeIds.end()) {
                pipe.underRepair = newStatus;
                count++;
            }
        }
        logAction("Izmenen status remonta " + std::to_string(count) + " trub na: " + std::to_string(newStatus));
        std::cout << "Status remonta izmenen u " << count << " trub." << std::endl;
    }
    else if (choice == 2) {
        int count = 0;
        for (auto it = pipes.begin(); it != pipes.end(); ) {
            if (std::find(pipeIds.begin(), pipeIds.end(), it->id) != pipeIds.end()) {
                logAction("Udalenie truby ID: " + std::to_string(it->id));
                it = pipes.erase(it);
                count++;
            } else {
                ++it;
            }
        }
        std::cout << "Udaleno " << count << " trub." << std::endl;
    }
    else {
        std::cout << "Nevernyj vybor." << std::endl;
    }
}

void saveToFile() {
    std::string filename;
    std::cout << "Vvedite imja fajla dlja sohranenija: ";
    std::getline(std::cin, filename);
    
    std::ofstream file(filename);
    if (file.is_open()) {
        file << nextPipeId << std::endl;
        file << nextStationId << std::endl;
        
        file << pipes.size() << std::endl;
        for (const auto& pipe : pipes) {
            file << pipe.id << std::endl;
            file << pipe.name << std::endl;
            file << pipe.length << std::endl;
            file << pipe.diameter << std::endl;
            file << pipe.underRepair << std::endl;
        }
        
        file << stations.size() << std::endl;
        for (const auto& station : stations) {
            file << station.id << std::endl;
            file << station.name << std::endl;
            file << station.totalWorkshops << std::endl;
            file << station.workingWorkshops << std::endl;
            file << station.stationClass << std::endl;
        }
        
        logAction("Sohranenie dannyh v fajl: " + filename);
        std::cout << "Dannyye uspeshno sohraneny v fajl: " << filename << std::endl;
    } else {
        std::cout << "Oshibka sohranenija fajla!" << std::endl;
    }
}

void loadFromFile() {
    std::string filename;
    std::cout << "Vvedite imja fajla dlja zagruzki: ";
    std::getline(std::cin, filename);
    
    std::ifstream file(filename);
    if (file.is_open()) {
        pipes.clear();
        stations.clear();
        
        file >> nextPipeId;
        file >> nextStationId;
        clearInputBuffer();
        
        int pipeCount;
        file >> pipeCount;
        clearInputBuffer();
        for (int i = 0; i < pipeCount; i++) {
            Pipe pipe;
            file >> pipe.id;
            clearInputBuffer();
            std::getline(file, pipe.name);
            file >> pipe.length;
            file >> pipe.diameter;
            file >> pipe.underRepair;
            clearInputBuffer();
            pipes.push_back(pipe);
        }
        
        int stationCount;
        file >> stationCount;
        clearInputBuffer();
        for (int i = 0; i < stationCount; i++) {
            CompressorStation station;
            file >> station.id;
            clearInputBuffer();
            std::getline(file, station.name);
            file >> station.totalWorkshops;
            file >> station.workingWorkshops;
            file >> station.stationClass;
            clearInputBuffer();
            stations.push_back(station);
        }
        
        logAction("Zagruzka dannyh iz fajla: " + filename);
        std::cout << "Dannyye uspeshno zagruzheny iz fajla: " << filename << std::endl;
    } else {
        std::cout << "Oshibka zagruzki fajla!" << std::endl;
    }
}

int main() {
    int choice;
    
    std::cout << "Sistema upravlenija truboprovodnym transportom (v2.0)" << std::endl;
    
    do {
        std::cout << "\n=== GLAVNOE MENU ===" << std::endl;
        std::cout << "1. Dobavit trubu" << std::endl;
        std::cout << "2. Dobavit kompressornuju stanciju" << std::endl;
        std::cout << "3. Prosmotr vseh obektov" << std::endl;
        std::cout << "4. Redaktirovat trubu" << std::endl;
        std::cout << "5. Redaktirovat kompressornuju stanciju" << std::endl;
        std::cout << "6. Udalit trubu" << std::endl;
        std::cout << "7. Udalit kompressornuju stanciju" << std::endl;
        std::cout << "8. Poisk trub" << std::endl;
        std::cout << "9. Poisk KS" << std::endl;
        std::cout << "10. Paketnoe redaktirovanie trub" << std::endl;
        std::cout << "11. Sohranit v fajl" << std::endl;
        std::cout << "12. Zagruzit iz fajla" << std::endl;
        std::cout << "0. Vyhod" << std::endl;
        std::cout << "Vash vybor: ";
        
        while (!(std::cin >> choice)) {
            std::cout << "Nevernyj vvod. Vvedite chislo: ";
            clearInputBuffer();
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1: addPipe(); break;
            case 2: addCompressorStation(); break;
            case 3: displayAllObjects(); break;
            case 4: editPipe(); break;
            case 5: editCompressorStation(); break;
            case 6: deletePipe(); break;
            case 7: deleteCompressorStation(); break;
            case 8: searchPipes(); break;
            case 9: searchStations(); break;
            case 10: batchEditPipes(); break;
            case 11: saveToFile(); break;
            case 12: loadFromFile(); break;
            case 0: 
                std::cout << "Vyhod iz programmy. Do svidanija!" << std::endl;
                logAction("Vyhod iz programmy");
                break;
            default: 
                std::cout << "Nevernyj vybor. Poprobujte snova." << std::endl;
        }
        
    } while (choice != 0);
    
    return 0;
}
