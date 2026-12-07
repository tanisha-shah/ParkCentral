#include <bits/stdc++.h>
using namespace std;

// function for string comparison
string toLowerCase(const string &str)
{
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

bool caseInsensitiveEquals(const string &str1, const string &str2)
{
    return toLowerCase(str1) == toLowerCase(str2);
}

// function for vehicle number validation
bool isValidVehicleNumber(const string &vehicleNum)
{
    if (vehicleNum.length() != 10)
        return false;

    for (int i = 0; i < 10; i++)
    {
        char c = vehicleNum[i];

        if (i < 2)
        {
            if (!isalpha(c))
                return false;
        }
        else if (i < 4)
        {
            if (!isdigit(c))
                return false;
        }
        else if (i < 6)
        {
            if (!isalpha(c))
                return false;
        }
        else
        {
            if (!isdigit(c))
                return false;
        }
    }

    return true;
}

// function to format time_t to readable string
string formatTime(time_t timeValue)
{
    char buffer[100];
    struct tm *timeinfo = localtime(&timeValue);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    return string(buffer);
}

// Base class for Vehicle
class Vehicle
{
protected:
    string vehicleNumber;
    string vehicleType;

public:
    Vehicle(string vNum, string vType) : vehicleNumber(vNum), vehicleType(vType) {}

    // Virtual destructor
    virtual ~Vehicle() {}

    // Pure virtual function
    virtual double getBaseRate() = 0;

    // Virtual function for displaying vehicle info
    virtual void displayInfo()
    {
        cout << "Vehicle Number: " << vehicleNumber << " | Type: " << vehicleType;
    }

    string getVehicleNumber() { return vehicleNumber; }
    string getVehicleType() { return vehicleType; }
};

// Derived class for Two Wheeler
class TwoWheeler : public Vehicle
{
public:
    TwoWheeler(string vNum) : Vehicle(vNum, "2-Wheeler") {}

    // Override virtual function
    double getBaseRate() override
    {
        return 20.0; // base rate
    }
    void displayInfo() override
    {
        Vehicle::displayInfo();
        cout << " | Base Rate: Rs." << getBaseRate() << "/hour" << endl;
    }
};
// Derived class for Four Wheeler
class FourWheeler : public Vehicle
{
public:
    FourWheeler(string vNum) : Vehicle(vNum, "4-Wheeler") {}

    double getBaseRate() override
    {
        return 50.0; // base rate
    }

    void displayInfo() override
    {
        Vehicle::displayInfo();
        cout << " | Base Rate: Rs." << getBaseRate() << "/hour" << endl;
    }
};

// Derived class for Heavy Vehicle
class HeavyVehicle : public Vehicle
{
public:
    HeavyVehicle(string vNum) : Vehicle(vNum, "Heavy Vehicle") {}

    double getBaseRate() override
    {
        return 100.0; // base rate
    }
    void displayInfo() override
    {
        Vehicle::displayInfo();
        cout << " | Base Rate: Rs." << getBaseRate() << "/hour" << endl;
    }
};
// class to store booking information
class Booking
{
private:
    static int bookingCounter;
    int bookingId;
    string userName;
    string parkingLotName;
    string cityName;
    Vehicle *vehicle;
    bool isPreBooked;
    double totalCost;
    int durationHours;
    time_t bookingTime;
    time_t entryTime;
    time_t expectedExitTime;

public:
    // Constructor with member initializer list
    Booking(string uName, string pLot, string city, Vehicle *v, bool prebook, int hours, time_t entry = 0)
        : userName(uName), parkingLotName(pLot), cityName(city),
          vehicle(v), isPreBooked(prebook), durationHours(hours)
    {

        bookingId = ++bookingCounter;
        bookingTime = time(0);

        // Set entry time - use provided time for pre-bookings, current time for on-spot
        if (entry == 0)
        {
            entryTime = time(0); // Current time for on-spot bookings
        }
        else
        {
            entryTime = entry; // Provided time for pre-bookings
        }
        // Calculate expected exit time
        expectedExitTime = entryTime + (durationHours * 3600); // Add hours in seconds

        // calling virtual function through base class pointer
        double baseRate = vehicle->getBaseRate();
        if (isPreBooked)
        {
            totalCost = baseRate * durationHours;
        }
        else
        {
            totalCost = baseRate * durationHours * 1.3;
        }
    }
    ~Booking() {}

    void displayBooking()
    {
        cout << "\n---------------------------------------------------------" << endl;
        cout << "  Booking ID: " << bookingId << endl;
        cout << "  User: " << userName << " | City: " << cityName << endl;
        cout << "  Parking Lot: " << parkingLotName << endl;
        cout << "  Vehicle: " << vehicle->getVehicleNumber()
             << " (" << vehicle->getVehicleType() << ")" << endl;
        cout << "  Type: " << (isPreBooked ? "Pre-Booked" : "On-Spot(+30%)") << endl;
        cout << "  Duration: " << durationHours << " hours" << endl;
        cout << "  Entry Time: " << formatTime(entryTime) << endl;
        cout << "  Expected Exit Time: " << formatTime(expectedExitTime) << endl;
        cout << "  Total Cost: Rs." << fixed << setprecision(2) << totalCost << endl;
        cout << "---------------------------------------------------------" << endl;
    }

    double getTotalCost() { return totalCost; }
    string getCityName() { return cityName; }
    string getUserName() { return userName; }
    int getBookingId() { return bookingId; }

    // Save booking to file
    void saveToFile(ofstream &file)
    {
        file << bookingId << "," << userName << "," << cityName << ","
             << parkingLotName << "," << vehicle->getVehicleNumber() << ","
             << vehicle->getVehicleType() << "," << isPreBooked << ","
             << durationHours << "," << totalCost << ","
             << formatTime(entryTime) << "," << formatTime(expectedExitTime) << endl;
    }
};

int Booking::bookingCounter = 0;

class ParkingLot
{
private:
    string lotName;
    int totalSlots;
    int availableSlots;

public:
    // Constructor
    ParkingLot(string name, int slots) : lotName(name), totalSlots(slots), availableSlots(slots)
    {
        // cout << "ParkingLot created: " << lotName
        //      << " with " << totalSlots << " slots" << endl;
    }

    // Destructor
    ~ParkingLot() {}

    bool bookSlot()
    {
        if (availableSlots > 0)
        {
            availableSlots--;
            return true;
        }
        return false;
    }

    void releaseSlot()
    {
        if (availableSlots < totalSlots)
        {
            availableSlots++;
        }
    }

    void displayInfo()
    {
        cout << lotName << " | Total: " << totalSlots
             << " | Available: " << availableSlots << " | Occupied: "
             << (totalSlots - availableSlots) << endl;
    }

    string getName() { return lotName; }
    int getAvailableSlots() { return availableSlots; }
};

class User
{
private:
    string userName;
    string phoneNumber;
    vector<string> cities;

public:
    // Constructor
    User(string name, string phone) : userName(name), phoneNumber(phone)
    {
    }

    // Destructor
    ~User()
    {
    }

    void addCity(string city)
    {
        cities.push_back(city);
    }

    bool isRegisteredInCity(string city)
    {
        for (const string &c : cities)
        {
            if (caseInsensitiveEquals(c, city))
                return true;
        }
        return false;
    }

    void displayInfo()
    {
        cout << "\nUser: " << userName << " | Phone: " << phoneNumber << endl;
        cout << "   Registered Cities: ";
        for (size_t i = 0; i < cities.size(); i++)
        {
            cout << cities[i];
            if (i < cities.size() - 1)
                cout << ", ";
        }
        cout << endl;
    }

    string getName() { return userName; }
    string getPhone() { return phoneNumber; }
};

// manages parking lots
class City
{
private:
    string cityName;
    vector<ParkingLot *> parkingLots; // pointers for dynamic allocation
    double totalRevenue;

public:
    // Constructor
    City(string name) : cityName(name), totalRevenue(0.0) {}
    // Destructor
    ~City()
    {
        for (ParkingLot *lot : parkingLots)
        {
            delete lot;
        }
    }

    void addParkingLot(string lotName, int slots)
    {
        ParkingLot *newLot = new ParkingLot(lotName, slots);
        parkingLots.push_back(newLot);
    }

    void displayParkingLots()
    {
        cout << "\nCity: " << cityName << " - Parking Lots:" << endl;
        cout << "---------------------------------------------------------" << endl;
        for (size_t i = 0; i < parkingLots.size(); i++)
        {
            cout << (i + 1) << ". ";
            parkingLots[i]->displayInfo();
        }
    }

    ParkingLot *getParkingLot(int index)
    {
        if (index >= 0 && index < (int)parkingLots.size())
        {
            return parkingLots[index];
        }
        return nullptr;
    }

    void addRevenue(double amount)
    {
        totalRevenue += amount;
    }

    string getName() { return cityName; }
    double getRevenue() { return totalRevenue; }
    int getParkingLotCount() { return parkingLots.size(); }
};

class ParkingManagementSystem
{
private:
    vector<City *> cities;
    vector<User *> users;
    vector<Booking *> bookings;

public:
    // Constructor
    ParkingManagementSystem()
    {
        cout << "\n ___________________________________________________________" << endl;
        cout << "|                                                           |" << endl;
        cout << "|           SMART PARKING LOT MANAGEMENT SYSTEM             |" << endl;
        cout << "|___________________________________________________________|\n"
             << endl;
    }

    // Destructor
    ~ParkingManagementSystem()
    {

        for (Booking *b : bookings)
            delete b;
        for (User *u : users)
            delete u;
        for (City *c : cities)
            delete c;
    }

    // Add city
    void addCity(string cityName)
    {
        // Check if city already exists
        if (findCity(cityName))
        {
            cout << " City '" << cityName << "' already exists!\n"
                 << endl;
            return;
        }

        City *newCity = new City(cityName);
        cities.push_back(newCity);
        cout << " City '" << cityName << "' added successfully!\n"
             << endl;
    }

    // Add parking lot to a city
    void addParkingLotToCity(string cityName, string lotName, int slots)
    {
        City *city = findCity(cityName);
        if (city)
        {
            city->addParkingLot(lotName, slots);
            cout << "Parking lot '" << lotName << "' added to " << cityName << "!\n"
                 << endl;
        }
        else
        {
            cout << " City not found!\n"
                 << endl;
        }
    }

    // Register user
    void registerUser(string userName, string phone, vector<string> cityNames)
    {
        // Check if user already exists
        if (findUser(userName))
        {
            cout << " User '" << userName << "' already exists!\n"
                 << endl;
            return;
        }

        // Check if all specified cities exist
        vector<string> missingCities;
        for (const string &city : cityNames)
        {
            if (!findCity(city))
            {
                missingCities.push_back(city);
            }
        }

        // If any cities are missing, display error and return
        if (!missingCities.empty())
        {
            cout << "Cannot register user! The following cities do not exist:\n";
            for (const string &city : missingCities)
            {
                cout << "    - " << city << endl;
            }
            cout << " Please add these cities first using Admin Dashboard.\n"
                 << endl;
            return;
        }

        User *newUser = new User(userName, phone);
        for (const string &city : cityNames)
        {
            newUser->addCity(city);
        }
        users.push_back(newUser);
        cout << " User '" << userName << "' registered successfully!\n"
             << endl;
    }

    // Display all cities
    void displayAllCities()
    {
        cout << "\nAvailable Cities:" << endl;
        cout << "---------------------------------------------------------" << endl;
        for (size_t i = 0; i < cities.size(); i++)
        {
            cout << (i + 1) << ". " << cities[i]->getName() << endl;
        }
    }

    // Display parking lots in a city
    void displayParkingLots(string cityName)
    {
        City *city = findCity(cityName);
        if (city)
        {
            city->displayParkingLots();
        }
        else
        {
            cout << " City not found!\n"
                 << endl;
        }
    }

    // Book parking slot
    void bookParkingSlot(string userName, string cityName, int lotIndex,
                         string vehicleNum, int vehicleType, bool isPreBooked, int hours, time_t entryTime = 0)
    {

        User *user = findUser(userName);
        City *city = findCity(cityName);

        if (!user)
        {
            cout << " User not found!\n"
                 << endl;
            return;
        }

        if (!user->isRegisteredInCity(cityName))
        {
            cout << " User not registered in this city!\n"
                 << endl;
            return;
        }

        if (!city)
        {
            cout << " City not found!\n"
                 << endl;
            return;
        }

        ParkingLot *lot = city->getParkingLot(lotIndex);
        if (!lot)
        {
            cout << " Invalid parking lot!\n"
                 << endl;
            return;
        }

        if (!lot->bookSlot())
        {
            cout << " No slots available in this parking lot!\n"
                 << endl;
            return;
        }

        Vehicle *vehicle = nullptr;

        switch (vehicleType)
        {
        case 1:
            vehicle = new TwoWheeler(vehicleNum);
            break;
        case 2:
            vehicle = new FourWheeler(vehicleNum);
            break;
        case 3:
            vehicle = new HeavyVehicle(vehicleNum);
            break;
        default:
            cout << " Invalid vehicle type!\n"
                 << endl;
            lot->releaseSlot();
            return;
        }

        // Create booking
        Booking *booking = new Booking(userName, lot->getName(), cityName,
                                       vehicle, isPreBooked, hours, entryTime);
        bookings.push_back(booking);

        // Add revenue to city
        city->addRevenue(booking->getTotalCost());

        cout << "\n Booking successful!" << endl;
        booking->displayBooking();
    }

    // View all bookings for a user
    void viewUserBookings(string userName)
    {
        cout << "\nBookings for User: " << userName << endl;
        cout << "---------------------------------------------------------" << endl;

        bool found = false;
        for (Booking *b : bookings)
        {
            if (caseInsensitiveEquals(b->getUserName(), userName))
            {
                b->displayBooking();
                found = true;
            }
        }

        if (!found)
        {
            cout << "No bookings found for this user." << endl;
        }
    }

    // View all users
    void viewAllUsers()
    {
        cout << "\nRegistered Users:" << endl;
        cout << "---------------------------------------------------------" << endl;
        for (User *u : users)
        {
            u->displayInfo();
        }
    }
    // view revenue
    void viewRevenueReport()
    {
        cout << "\nRevenue Report by City:" << endl;
        cout << "---------------------------------------------------------" << endl;

        double totalRevenue = 0.0;
        for (City *city : cities)
        {
            cout << city->getName() << ": Rs."
                 << fixed << setprecision(2) << city->getRevenue() << endl;
            totalRevenue += city->getRevenue();
        }

        cout << "---------------------------------------------------------" << endl;
        cout << "Total Revenue: Rs." << fixed << setprecision(2) << totalRevenue << endl;
    }

    // Save all bookings in a file
    void saveBookingsToFile()
    {
        ofstream file("bookings.txt");
        if (file.is_open())
        {
            file << "BookingID,UserName,City,ParkingLot,VehicleNum,VehicleType,PreBooked,Hours,Cost,EntryTime,ExpectedExitTime\n";
            for (Booking *b : bookings)
            {
                b->saveToFile(file);
            }
            file.close();
            cout << " Bookings saved to 'bookings.txt' successfully!\n"
                 << endl;
        }
        else
        {
            cout << " Unable to open file for writing!\n"
                 << endl;
        }
    }

private:
    City *findCity(string cityName)
    {
        for (City *c : cities)
        {
            if (caseInsensitiveEquals(c->getName(), cityName))
                return c;
        }
        return nullptr;
    }

    User *findUser(string userName)
    {
        for (User *u : users)
        {
            if (caseInsensitiveEquals(u->getName(), userName))
                return u;
        }
        return nullptr;
    }
};

void displayMainMenu()
{
    cout << "\n __________________________________________________________" << endl;
    cout << "|                                                          |" << endl;
    cout << "|           SMART PARKING LOT MANAGEMENT SYSTEM            |" << endl;
    cout << "|__________________________________________________________|" << endl;
    cout << "|                                                          |" << endl;
    cout << "|  1. Admin Dashboard                                      |" << endl;
    cout << "|  2. User Operations                                      |" << endl;
    cout << "|  3. View All Cities                                      |" << endl;
    cout << "|  4. View All Users                                       |" << endl;
    cout << "|  5. Save Bookings to File                                |" << endl;
    cout << "|  6. Exit                                                 |" << endl;
    cout << "|__________________________________________________________|" << endl;
    cout << "Enter your choice: ";
}

void displayAdminMenu()
{
    cout << "\n __________________________________________________________" << endl;
    cout << "|                                                          |" << endl;
    cout << "|                     ADMIN DASHBOARD                      |" << endl;
    cout << "|__________________________________________________________|" << endl;
    cout << "|                                                          |" << endl;
    cout << "|  1. Add New City                                         |" << endl;
    cout << "|  2. Add Parking Lot to City                              |" << endl;
    cout << "|  3. View Revenue Report                                  |" << endl;
    cout << "|  4. Back to Main Menu                                    |" << endl;
    cout << "|__________________________________________________________|" << endl;
    cout << "Enter your choice: ";
}

void displayUserMenu()
{
    cout << "\n __________________________________________________________" << endl;
    cout << "|                                                          |" << endl;
    cout << "|                    USER OPERATIONS                       |" << endl;
    cout << "|__________________________________________________________|" << endl;
    cout << "|                                                          |" << endl;
    cout << "|  1. Register New User                                    |" << endl;
    cout << "|  2. View Parking Lots in City                            |" << endl;
    cout << "|  3. Book Parking Slot (Pre-Booked)                       |" << endl;
    cout << "|  4. Book Parking Slot (On-Spot)                          |" << endl;
    cout << "|  5. View My Bookings                                     |" << endl;
    cout << "|  6. Back to Main Menu                                    |" << endl;
    cout << "|__________________________________________________________|" << endl;
    cout << "Enter your choice: ";
}

int main()
{
    ParkingManagementSystem system;

    system.addCity("Mumbai");
    system.addCity("Delhi");
    system.addCity("Bangalore");

    system.addParkingLotToCity("Mumbai", "Andheri Parking", 50);
    system.addParkingLotToCity("Mumbai", "Bandra Complex", 30);
    system.addParkingLotToCity("Delhi", "Connaught Place", 40);
    system.addParkingLotToCity("Bangalore", "MG Road Parking", 60);

    int mainChoice;
    bool running = true;

    while (running)
    {
        displayMainMenu();
        cin >> mainChoice;

        switch (mainChoice)
        {
        case 1:
        { // Admin Dashboard
            int adminChoice;
            bool adminMenu = true;

            while (adminMenu)
            {
                displayAdminMenu();
                cin >> adminChoice;

                switch (adminChoice)
                {
                case 1:
                { // Add City
                    string cityName;
                    cout << "Enter city name: ";
                    cin.ignore();
                    getline(cin, cityName);
                    system.addCity(cityName);
                    break;
                }
                case 2:
                { // Add Parking Lot
                    string cityName, lotName;
                    int slots;
                    cout << "Enter city name: ";
                    cin.ignore();
                    getline(cin, cityName);
                    cout << "Enter parking lot name: ";
                    getline(cin, lotName);
                    cout << "Enter number of slots: ";
                    cin >> slots;
                    system.addParkingLotToCity(cityName, lotName, slots);
                    break;
                }
                case 3: // Revenue Report
                    system.viewRevenueReport();
                    break;
                case 4:
                    adminMenu = false;
                    break;
                default:
                    cout << "Invalid choice!" << endl;
                }
            }
            break;
        }
        case 2:
        { // User Operations
            int userChoice;
            bool userMenu = true;

            while (userMenu)
            {
                displayUserMenu();
                cin >> userChoice;

                switch (userChoice)
                {
                case 1:
                { // Register User
                    string userName, phone, city;
                    int numCities;
                    vector<string> userCities;

                    cout << "Enter user name: ";
                    cin.ignore();
                    getline(cin, userName);
                    cout << "Enter phone number: ";
                    getline(cin, phone);
                    cout << "How many cities to register in? ";
                    cin >> numCities;
                    cin.ignore();
                    for (int i = 0; i < numCities; i++)
                    {
                        cout << "Enter city " << (i + 1) << ": ";
                        getline(cin, city);
                        userCities.push_back(city);
                    }

                    system.registerUser(userName, phone, userCities);
                    break;
                }
                case 2:
                { // View Parking Lots
                    string cityName;
                    cout << "Enter city name: ";
                    cin.ignore();
                    getline(cin, cityName);
                    system.displayParkingLots(cityName);
                    break;
                }
                case 3: // Pre-Booked Parking
                case 4:
                { // On-Spot Parking
                    string userName, cityName, vehicleNum;
                    int lotIndex, vehicleType, hours;
                    bool isPreBooked = (userChoice == 3);

                    cout << "Enter your name: ";
                    cin.ignore();
                    getline(cin, userName);
                    cout << "Enter city name: ";
                    getline(cin, cityName);

                    system.displayParkingLots(cityName);

                    cout << "Select parking lot (enter number): ";
                    cin >> lotIndex;
                    lotIndex--;

                    cout << "\nVehicle Types:\n1. 2-Wheeler (Rs.20/hr)\n2. 4-Wheeler (Rs.50/hr)\n3. Heavy Vehicle (Rs.100/hr)\n";
                    cout << "Select vehicle type: ";
                    cin >> vehicleType;

                    cout << "Enter vehicle number(e.g. GJ01AB1234): ";
                    cin.ignore();
                    getline(cin, vehicleNum);

                    // Validate vehicle number format
                    while (!isValidVehicleNumber(vehicleNum))
                    {
                        cout << "Invalid vehicle number format! Please enter in format (2 letters + 2 digits + 2 letters + 4 digits): ";
                        getline(cin, vehicleNum);
                    }

                    cout << "Enter parking duration (hours): ";
                    cin >> hours;

                    time_t entryTime = 0; // Default for on-spot bookings

                    if (isPreBooked)
                    {
                        int year, month, day, hour, minute;
                        cout << "\nEnter entry date and time:" << endl;
                        cout << "Date (e.g., 1 12 2025): ";
                        cin >> day >> month >> year;
                        // cout << "Month (1-12): ";
                        // cin >> month;
                        // cout << "Day (1-31): ";
                        // cin >> day;
                        cout << "Hour (0-23): ";
                        cin >> hour;
                        cout << "Minute (0-59): ";
                        cin >> minute;

                        // Create tm structure and convert to time_t
                        struct tm entry_tm = {0};
                        entry_tm.tm_year = year - 1900;
                        entry_tm.tm_mon = month - 1;
                        entry_tm.tm_mday = day;
                        entry_tm.tm_hour = hour;
                        entry_tm.tm_min = minute;
                        entry_tm.tm_sec = 0;

                        entryTime = mktime(&entry_tm);

                        if (entryTime == -1)
                        {
                            cout << "Invalid date/time entered! Using current time instead." << endl;
                            entryTime = time(0);
                        }
                    }

                    system.bookParkingSlot(userName, cityName, lotIndex,
                                           vehicleNum, vehicleType, isPreBooked, hours, entryTime);
                    break;
                }
                case 5:
                { // View Bookings
                    string userName;
                    cout << "Enter your name: ";
                    cin.ignore();
                    getline(cin, userName);
                    system.viewUserBookings(userName);
                    break;
                }
                case 6:
                    userMenu = false;
                    break;
                default:
                    cout << "Invalid choice!" << endl;
                }
            }
            break;
        }
        case 3: // View All Cities
            system.displayAllCities();
            break;
        case 4: // View All Users
            system.viewAllUsers();
            break;
        case 5: // Save to File
            system.saveBookingsToFile();
            break;
        case 6: // Exit
            cout << "\nThank you for using Smart Parking System!" << endl;
            running = false;
            break;
        default:
            cout << " Invalid choice! Please try again." << endl;
        }
    }
    return 0;
}
