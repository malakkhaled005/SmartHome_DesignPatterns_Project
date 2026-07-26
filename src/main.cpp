#include <iostream>
#include <string>
#include <limits>
#include "facade/SHfacade.h"

using namespace std;

// ── Helpers ───────────────────────────────────────────────────────────────────
void clearInput() { cin.ignore(numeric_limits<streamsize>::max(), '\n'); }

void printLine(char c = '-', int n = 50) { cout << string(n, c) << "\n"; }

// ── Menu printers ─────────────────────────────────────────────────────────────
void printMainMenu() {
    printLine('=');
    cout << "   SMART HOME AUTOMATION SYSTEM\n";
    printLine('=');
    cout << " 1. Setup Demo (auto-build rooms + devices)\n";
    cout << " 2. Brand Management\n";
    cout << " 3. Create Group\n";
    cout << " 4. Add Device to Group\n";
    cout << " 5. Device & Group Control\n";
    cout << " 6. Automation Modes\n";
    cout << " 7. Security / Observer Demo\n";
    cout << " 8. Undo Last Command\n";
    cout << " 9. Print System Status\n";
    cout << " 0. Exit\n";
    printLine();
    cout << "Choice: ";
}

void printControlMenu() {
    cout << "\n--- Control Menu ---\n";
    cout << " 1. Turn ON  a group\n";
    cout << " 2. Turn OFF a group\n";
    cout << " 3. Turn ON  all lights\n";
    cout << " 4. Turn OFF all lights\n";
    cout << " 0. Back\n";
    cout << "Choice: ";
}

void printAutomationMenu() {
    cout << "\n--- Automation Menu ---\n";
    cout << " 1. Apply Energy Saving Mode to a group\n";
    cout << " 2. Apply Comfort Mode to a group\n";
    cout << " 0. Back\n";
    cout << "Choice: ";
}

void printBrandMenu() {
    cout << "\n--- Brand Menu ---\n";
    cout << " 1. Switch to Amazon\n";
    cout << " 2. Switch to Apple\n";
    cout << " 0. Back\n";
    cout << "Choice: ";
}

// ── Demo setup: builds a realistic house layout ──────────────────────────────
void runDemoSetup(SHfacade& home,
                  MotionSensor*&  hallwaySensor,
                  Light*&         hallwayLight,
                  SmartDoorLock*& frontDoor,
                  securityCam*&   frontCam)
{
    printLine('*');
    cout << "  AUTO DEMO SETUP\n";
    printLine('*');

    // ── Groups ──────────────────────────────────────────────────────────────
    home.createGroup("LivingRoom");
    home.createGroup("Bedroom");
    home.createGroup("Hallway");
    home.createGroup("Security");
    home.createGroup("FirstFloor");

    // ── Living Room ─────────────────────────────────────────────────────────
    home.addLED         ("LR_LED1",       "LivingRoom");
    (void)home.addHallogen    ("LR_Halogen",    "LivingRoom");
    (void)home.addEcoThermostat("LR_Eco_Thermo","LivingRoom");
    securityCam* lrc = home.addWirelessCam ("LR_Camera",     "LivingRoom");
    home.addDeviceToGroup(lrc, "Security");

    // ── Bedroom ─────────────────────────────────────────────────────────────
    (void)home.addLED              ("Bed_LED",        "Bedroom");
    (void)home.addHumidityThermostat("Bed_HumidThermo","Bedroom");
    hallwaySensor    = home.addMotionSensor      ("Bed_Motion",     "Bedroom");

    // ── Hallway ─────────────────────────────────────────────────────────────
    hallwayLight     = home.addLED       ("Hallway_LED",  "Hallway");
    frontDoor        = home.addDoorLock  ("FrontDoor",    "Hallway");
    frontCam         = home.addWiredCam  ("FrontCam",     "Hallway");
    home.addDeviceToGroup(frontDoor, "Security");
    home.addDeviceToGroup(frontCam,  "Security");

    // ── External (legacy) thermostat via Adapter ─────────────────────────────
    (void)home.addExternalThermostat("LegacyThermo", "LivingRoom");

    // ── Observer wiring ──────────────────────────────────────────────────────
    home.linkMotionToLight  (hallwaySensor, hallwayLight);   // motion -> light
    home.linkDoorLockToCamera(frontDoor,    frontCam);       // door unlock -> cam records

    // ── Composite: nest groups into FirstFloor ───────────────────────────────
    Dgroup* living   = nullptr;
    Dgroup* hallway  = nullptr;
    // We need the group pointers – createGroup returns them:
    // (already created above; re-fetch via turnOn trick is not needed,
    //  so we just call createGroup which returns existing group)
    living  = home.createGroup("LivingRoom"); // returns existing
    hallway = home.createGroup("Hallway");
    home.addGroupToGroup(living,  "FirstFloor");
    home.addGroupToGroup(hallway, "FirstFloor");

    // Turn on some devices to show initial state
    home.turnOnGroup("LivingRoom");
    home.turnOnGroup("Bedroom");

    printLine('*');
    cout << "  Demo setup complete!\n";
    printLine('*');
}

// ── Main ──────────────────────────────────────────────────────────────────────
int main() {
    SHfacade home;

    // Pointers that the demo populates so the observer demo can use them
    MotionSensor*  hallwaySensor = nullptr;
    Light*         hallwayLight  = nullptr;
    SmartDoorLock* frontDoor     = nullptr;
    securityCam*   frontCam      = nullptr;
    bool           demoRan       = false;

    int choice;
    while (true) {
        printMainMenu();
        cin >> choice;
        clearInput();

        switch (choice) {

        // ── 0: Exit ────────────────────────────────────────────────────────
        case 0:
            cout << "Goodbye! Smart Home shutting down.\n";
            return 0;

        // ── 1: Demo setup ─────────────────────────────────────────────────
        case 1:
            if (demoRan) { cout << "Demo already ran. Restart the program to run again.\n"; break; }
            runDemoSetup(home, hallwaySensor, hallwayLight, frontDoor, frontCam);
            demoRan = true;
            break;

        // ── 2: Brand management ───────────────────────────────────────────
        case 2: {
            int b;
            printBrandMenu();
            cin >> b; clearInput();
            if      (b == 1) home.setBrand("Amazon");
            else if (b == 2) home.setBrand("Apple");
            break;
        }

        // ── 3: Create group ───────────────────────────────────────────────
        case 3: {
            cout << "Enter group name: ";
            string gname; getline(cin, gname);
            home.createGroup(gname);
            break;
        }

        // ── 4: Add device to group ────────────────────────────────────────
        case 4: {
            cout << "Enter group name to add device into: ";
            string gname; getline(cin, gname);
            cout << "Device type:\n"
                 << " 1.LED  2.Hallogen  3.EcoThermo  4.HumidThermo\n"
                 << " 5.WiredCam  6.WirelessCam  7.DoorLock  8.MotionSensor\n"
                 << " 9.ExternalThermo\n"
                 << "Choice: ";
            int dt; cin >> dt; clearInput();
            cout << "Device name: ";
            string dname; getline(cin, dname);
            switch(dt){
                case 1: home.addLED(dname, gname);              break;
                case 2: home.addHallogen(dname, gname);         break;
                case 3: home.addEcoThermostat(dname, gname);    break;
                case 4: home.addHumidityThermostat(dname, gname); break;
                case 5: home.addWiredCam(dname, gname);         break;
                case 6: home.addWirelessCam(dname, gname);      break;
                case 7: home.addDoorLock(dname, gname);         break;
                case 8: home.addMotionSensor(dname, gname);     break;
                case 9: home.addExternalThermostat(dname, gname); break;
                default: cout << "Invalid type.\n";
            }
            break;
        }

        // ── 5: Device & group control ─────────────────────────────────────
        case 5: {
            int c;
            printControlMenu();
            cin >> c; clearInput();
            switch(c){
                case 1: { cout<<"Group name: "; string g; getline(cin,g); home.turnOnGroup(g);  break; }
                case 2: { cout<<"Group name: "; string g; getline(cin,g); home.turnOffGroup(g); break; }
                case 3: home.turnOnAllLights();  break;
                case 4: home.turnOffAllLights(); break;
                default: break;
            }
            break;
        }

        // ── 6: Automation modes ───────────────────────────────────────────
        case 6: {
            int a;
            printAutomationMenu();
            cin >> a; clearInput();
            if (a == 0) break;
            cout << "Group name: ";
            string g; getline(cin, g);
            if      (a == 1) home.activateEnergySavingMode(g);
            else if (a == 2) home.activateComfortMode(g);
            break;
        }

        // ── 7: Security / Observer demo ───────────────────────────────────
        case 7: {
            if (!demoRan) {
                cout << "Run the Demo Setup first (option 1).\n"; break;
            }
            cout << "\n--- Security / Observer Demo ---\n";
            cout << "1. Simulate night motion in hallway\n";
            cout << "2. Arm front door then unlock it (triggers camera)\n";
            cout << "Choice: ";
            int sec; cin >> sec; clearInput();

            if (sec == 1) {
                cout << "\n[Simulating night motion...]\n";
                hallwaySensor->turnOn();
                hallwaySensor->detectMotion(true);   // night=true
                cout << "Hallway light status: " << hallwayLight->getStatus() << "\n";
            }
            else if (sec == 2) {
                cout << "\n[Arming front door...]\n";
                frontDoor->arm();
                cout << "[Unlocking front door while armed — camera should alert!]\n";
                frontDoor->unlock();
                cout << "Camera status: " << frontCam->getStatus() << "\n";
            }
            break;
        }

        // ── 8: Undo ───────────────────────────────────────────────────────
        case 8:
            home.undoLastCommand();
            break;

        // ── 9: Print status ───────────────────────────────────────────────
        case 9: {
            cout << "\n 1. Full system status\n 2. Single group status\nChoice: ";
            int s; cin >> s; clearInput();
            if (s == 1) {
                home.printSystemStatus();
            } else if (s == 2) {
                cout << "Group name: ";
                string g; getline(cin, g);
                home.printGroupStatus(g);
            }
            break;
        }

        default:
            cout << "Invalid choice. Try again.\n";
        }
    }
}