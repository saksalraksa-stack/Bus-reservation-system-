#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;
//================================================================================================================
class Bus_Reservation{
    public:
        int Seat, Cost;
        string Bus_Name;
        bool IsBooked;
};
vector<Bus_Reservation> Vector_Bus_list;
//================================================================================================================
void displaySeats(bool updated ){

    if(updated){
        cout << "                          -------------------                     "<<endl;
        cout << "                          | NEW INFORMATION |                     "<<endl;
        cout << "                          -------------------                     "<<endl;
    }else{
        cout << "                          --------------------                    "<<endl;
        cout << "                          | SAME INFORMATION |                    "<<endl;
        cout << "                          --------------------                    "<<endl;
    }


    cout << "  =================================================================="<<endl;
    for ( unsigned int i = 0 ; i < Vector_Bus_list.size() ; ++i){
        cout <<"   "<< "("<< i + 1  << ")"<<" - " << "Bus name: "<< Vector_Bus_list[i].Bus_Name <<" | Seat: " << Vector_Bus_list[i].Seat << " | Cost: $ " << Vector_Bus_list[i].Cost << " | Status: "
            << (Vector_Bus_list[i].IsBooked ? "Booked" : "Available") << endl;
    }
    cout << "  =================================================================="<<endl;
}
//=================================================================================================================
int save_Data_from_vector_to_file(){
    int Newseat, Newcost;
    string New_Bus_name;
    bool NewisBooked;

    ofstream outFile("BusSeat.txt");

    if (!outFile.is_open()) {
        cout << "File not found.\n";
        return 1;
    }

    for ( int i =0; i < Vector_Bus_list.size(); ++i){
        New_Bus_name = Vector_Bus_list[ i ].Bus_Name;
        Newseat = Vector_Bus_list[ i ].Seat;
        Newcost = Vector_Bus_list[ i ].Cost;
        NewisBooked = Vector_Bus_list[ i ].IsBooked;

    outFile << New_Bus_name << " " <<Newseat << " " << Newcost << "  "<< (NewisBooked ? 1 : 0) << endl;
    }

    outFile.close();
    return 0;
}
//==================================================================================================================
int Read_Data_from_file() {
    int seat, cost;
    string bus_name;
    bool isBooked;
    Bus_Reservation tmp;

    ifstream inFile("BusSeat.txt");

    if (!inFile.is_open()) {
        cout << "  (!) File not found.\n";
        return 1;
    }
    Vector_Bus_list.clear();

     while (inFile >> bus_name >> seat >> cost >> isBooked) {
        tmp.Bus_Name = bus_name;
        tmp.Seat = seat;
        tmp.Cost = cost;
        tmp.IsBooked = isBooked;
        Vector_Bus_list.push_back(tmp);
    }

    displaySeats(false);
    inFile.close();
    return 0;
}
//===================================================================================================================
int Read_Data_from_file_to_vector() {
    int seat, cost;
    string bus_name;
    bool isBooked;
    bool updated = false;

    ifstream inFile("BusSeat.txt");
    Bus_Reservation tmpreservation;

    if (!inFile.is_open()) {
        cout << "  (!) File not found.\n";
        return 1;
    }

    cout << "  |                  ======BUS RESERVATION SYSTEM======                    |"<<endl;
    cout << "  -------------------------------------------------------------------------- "<<endl;
    //int CountBus = 0;
    while (!inFile.eof()) {
        inFile >> bus_name;
        inFile >> seat;
        inFile >> cost;
        inFile >> isBooked;

        if ( inFile.good() ){
            tmpreservation.Bus_Name = bus_name;
            tmpreservation.Seat = seat;
            tmpreservation.Cost = cost;
            tmpreservation.IsBooked = isBooked;
            Vector_Bus_list.push_back( tmpreservation );
        }
    }
    displaySeats( updated );
    inFile.close();
    return 0;
}
//=================================================================================================================
void Edit_Data_of_seat() {
    int seat, cost;
    string bus_name;
    bool isBooked;
    bool updated = true;

    unsigned int seatID;
    cout << "  (?) Which seat do you want to edit? (1 to " << Vector_Bus_list.size() << ") : ";
    cin >> seatID;

    if ( cin.fail() == true ){
        cout << "  (!) Please input number, ONLY from (1 - "<< Vector_Bus_list.size() << ")" <<endl;
        cin.clear();
        cin.ignore( numeric_limits <streamsize>::max(), '\n');
        return;
    }

    if (seatID < 1 || seatID > Vector_Bus_list.size()) {
        cout << "  (!) Invalid seat number!\n";
        return;
    }

    if (Vector_Bus_list.empty()) {
        cout << "  (!) No seats available to edit!" << endl;
        return;
    }

    int EditedItem;
    cout << "  (+) Editing Seat #" << seatID << endl;
    cout << "  (?) 1 - Edit Name, Seat, Cost, and Booking Status \n"
            <<"  (?) 2 - Edit name and Booking status\n"
            <<"  (?) 3 - Edit Seat and Booking status\n"
            <<"  (?) 4 - Edit cost and Booking status \n"
            <<"  (?) 5 - Edit Booking status \n  (+) Choice: ";
    cin >> EditedItem;

    if (cin.fail()) {
        cout << "  (!) Invalid menu choice!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    switch (EditedItem) {
        case 1:
            cin.ignore();
            cout << "  (+) Enter new name: ";
            getline(cin, bus_name);
            Vector_Bus_list[seatID-1].Bus_Name = bus_name;
        //=========================================================
            cout << "  (+) Enter new Seat: ";
            cin >> seat;
            if (cin.fail()) {
                cout << "  (!) Please input number, ONLY!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
            }
            Vector_Bus_list[seatID-1].Seat = seat;
        //=========================================================
            cout << "  (+) Enter new cost: ";
            cin >> cost;
            if (cin.fail()) {
                cout << "  (!) Please input number, ONLY!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
            }
            Vector_Bus_list[seatID-1].Cost = cost;
        //=========================================================
            cout << "  (+) Enter booking status (1 = Booked, 0 = Available): ";
            cin >> isBooked;
            if (cin.fail()) {
                cout << "  (!) Please input 1 or 0 only!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
            }
            Vector_Bus_list[seatID-1].IsBooked = isBooked;
            break;

        case 2:
            cin.ignore();
            cout << "  (+) Enter new name: ";
            getline(cin, bus_name);
            Vector_Bus_list[seatID-1].Bus_Name = bus_name;
        //=========================================================
            cout << "  (+) Enter booking status (1 = Booked, 0 = Available): ";
            cin >> isBooked;
            if (cin.fail()) {
                cout << "  (!) Please input 1 or 0 only!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
            }
            Vector_Bus_list[seatID-1].IsBooked = isBooked;
            break;

        case 3:
            cin.ignore();
            cout << "  (+) Enter new Seat: ";
            cin >> seat;
            if (cin.fail()) {
                cout << "  (!) Please input number, ONLY!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
            }
            Vector_Bus_list[seatID-1].Seat = seat;
        //=========================================================
            cout << "  (+) Enter booking status (1 = Booked, 0 = Available): ";
            cin >> isBooked;
            if (cin.fail()) {
                cout << "  (!) Please input 1 or 0 only!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
            }
            Vector_Bus_list[seatID-1].IsBooked = isBooked;
            break;

        case 4:
            cin.ignore();
            cout << "  (+) Enter new cost: ";
            cin >> cost;
            if (cin.fail()) {
                cout << "  (!) Please input number, ONLY!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
            }
            Vector_Bus_list[seatID-1].Cost = cost;
        //=========================================================
            cout << "  (+) Enter booking status (1 = Booked, 0 = Available): ";
            cin >> isBooked;
            if (cin.fail()) {
                cout << "  (!) Please input 1 or 0 only!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
            }
            Vector_Bus_list[seatID-1].IsBooked = isBooked;
            break;

        case 5:
            cin.ignore();
            cout << "  (+) Enter booking status (1 = Booked, 0 = Available): ";
            cin >> isBooked;
            if (cin.fail()) {
                cout << "  (!) Please input 1 or 0 only!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
            }
            Vector_Bus_list[seatID-1].IsBooked = isBooked;
            break;

        default:
            cout << "  (!) Invalid option!"<<endl;
            updated = false;
    }
    if(updated){
        cout << "\n                   { Seat updated successfully!  }"<<endl;
    }else{
        cout << "\n                   { Seat updated unsuccessfully! }"<<endl;
    }

    displaySeats(updated);
    save_Data_from_vector_to_file();
}
//===================================================================================================================
void delete_seats() {
    unsigned int deleteID;
    bool updated = true;

    cout << "  (?) Which seat do you want to delete?" << endl;
    cout << "  (+) Please input number of seat from 1 to " << Vector_Bus_list.size() << ": ";
    cin >> deleteID;

     if ( cin.fail() == true ){
        cout << "  (!) Please input number, ONLY from (1 - "<< Vector_Bus_list.size() << ")" <<endl;
        cin.clear();
        cin.ignore( numeric_limits <streamsize>::max(), '\n');
        return;
    }

    if (deleteID < 1 || deleteID > Vector_Bus_list.size()) {
        cout << "  (!) Invalid seat number!" << endl;
        updated = false;
    } else {
        Vector_Bus_list.erase(Vector_Bus_list.begin() + (deleteID - 1));
        cout << "  (*) Seat deleted successfully!" << endl;
    }

    displaySeats(updated);
    save_Data_from_vector_to_file();
}
//===================================================================================================================
void delete_multiple_seats() {
    int count;
    cout << "  (?) How many seats do you want to delete? \n  (+) Enter the number of seats : ";
    cin >> count;

    if (cin.fail()) {
        cout << "  (!) Please input a valid number only!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (count <= 0) {
        cout << "  (!) Invalid number of seats!" << endl;
        return;
    }

    if (Vector_Bus_list.empty()) {
        cout << "  (!) No seats available to delete!" << endl;
        return;
    }

    vector<int> seatsToDelete;
    cout << "  (?) Enter the seat positions to delete (1 to " << Vector_Bus_list.size() << "):" << endl;

    for (int i = 0; i < count; i++) {
        int seatNum;
        cout << "     -> Seat #" << (i + 1) << ": ";
        cin >> seatNum;

        if (cin.fail()) {
            cout << "  (!) Invalid input! Must be a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (seatNum >= 1 && seatNum <= (int)Vector_Bus_list.size()) {
            // prevent duplicate seat numbers
            if (find(seatsToDelete.begin(), seatsToDelete.end(), seatNum) == seatsToDelete.end()) {
                seatsToDelete.push_back(seatNum);
            } else {
                cout << "  (!) Seat #" << seatNum << " already selected, skipping duplicate." << endl;
            }
        } else {
            cout << "  (!) Invalid seat number: " << seatNum << endl;
        }
    }

    // Sort in descending order to prevent index shifting issues
    sort(seatsToDelete.rbegin(), seatsToDelete.rend());

    bool updated = !seatsToDelete.empty();
    for (int id : seatsToDelete) {
        Vector_Bus_list.erase(Vector_Bus_list.begin() + (id - 1));
        cout << "  (*) Seat #" << id << " deleted successfully!" << endl;
    }

    if (!updated) {
        cout << "  (!) No valid seats deleted!" << endl;
    }

    displaySeats(updated);
    save_Data_from_vector_to_file();
}
//===================================================================================================================
void add_seats_to_any_position() {
    int addseat, addcost, position;
    string add_bus_name;
    bool addisBooked;
    bool updated = true;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear any leftover newline
    cout << "\n  (?) Please input seat information" << endl;
    cout << "  (+) Enter new bus name: ";
    getline(cin, add_bus_name); // use getline for full name (supports spaces)

    cout << "  (+) Enter new seat number: ";
    cin >> addseat;
    if (cin.fail()) {
        cout << "  (!) Please input a valid number only!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "  (+) Enter seat cost: ";
    cin >> addcost;
    if (cin.fail()) {
        cout << "  (!) Please input a valid number only!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "  (+) Enter booking status (1 = Booked, 0 = Available): ";
    cin >> addisBooked;
    if (cin.fail() || (addisBooked != 0 && addisBooked != 1)) {
        cout << "  (!) Please input 1 or 0 only!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "  (?) At which position do you want to insert? (1 to "
         << Vector_Bus_list.size() + 1 << "): ";
    cin >> position;
    if (cin.fail()) {
        cout << "  (!) Please input a valid number only!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    // Create new seat information object
    Bus_Reservation New_seat_information;
    New_seat_information.Bus_Name = add_bus_name;
    New_seat_information.Seat = addseat;
    New_seat_information.Cost = addcost;
    New_seat_information.IsBooked = addisBooked;

    // Validate position
    if (position < 1 || position > static_cast<int>(Vector_Bus_list.size()) + 1) {
        cout << "  (!) Invalid position!" << endl;
        cout << "  (*) Seat added unsuccessfully at position " << position << "!" << endl;
        updated = false;
    } else {
        Vector_Bus_list.insert(Vector_Bus_list.begin() + (position - 1), New_seat_information);
        cout << "  (*) Seat added successfully at position " << position << "!" << endl;
    }

    // Update display and file
    displaySeats(updated);
    save_Data_from_vector_to_file();
}

//====================================================================================================================
void add_seats_to_back_position(){
    int addseat, addcost;
    string add_bus_name;
    bool addisBooked;
    Bus_Reservation New_seat_information;


    cin.ignore();
    cout << "  (?) Please input seat information "<<endl;
    cout << "  (+) Enter New name:";
    cin >> add_bus_name;

    cout << "  (+) Enter New seat:";
    cin >> addseat;
    if (cin.fail()) {
        cout << "  (!) Please input number, ONLY!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "  (+) Enter new cost:";
    cin >> addcost;
    if (cin.fail()) {
        cout << "  (!) Please input number, ONLY!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "  (+) Enter booking status (1 = Booked, 0 = Available):";
    cin >> addisBooked;
    if (cin.fail()) {
        cout << "  (!) Please input 1 or 0 only!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    New_seat_information.Bus_Name = add_bus_name;
    New_seat_information.Seat = addseat;
    New_seat_information.Cost = addcost;
    New_seat_information.IsBooked = addisBooked;

    Vector_Bus_list.push_back( New_seat_information ); //in Case , we want inserts to the back
    cout << "  (*) Seat added successfully at position " << endl;

    displaySeats(true);
    save_Data_from_vector_to_file();
}
//=========================================================================================================================
void add_multiple_seats() {
    int number_of_seats;
    Bus_Reservation NewSeat;

    cout << "  (?) Enter number of seats to add: ";
    cin >> number_of_seats;

    for (int i = 0; i < number_of_seats; ++i) {
        cin.ignore();
        cout << "  (+) Enter bus name:";
        cin >> NewSeat.Bus_Name;

        cout << "  (+) Enter Seat number: ";
        cin >> NewSeat.Seat;
        if (cin.fail()) {
            cout << "  (!) Please input number, ONLY!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cout << "  (+) Enter Cost: ";
        cin >> NewSeat.Cost;
        if (cin.fail()) {
            cout << "  (!) Please input number, ONLY!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cout << "  (+) Enter Booking status (1 = Booked, 0 = Available): ";
        cin >> NewSeat.IsBooked;
        if (cin.fail()) {
            cout << "  (!) Please input 1 or 0 only!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        Vector_Bus_list.push_back(NewSeat);
    }

    cout << "  (*) " << number_of_seats << " seats added successfully!" << endl;

    displaySeats(true);
    save_Data_from_vector_to_file();
}
//============================================================================================================================
void Search_even_seats() {
    bool FlagFound = false;

    cout << "\n  (=^ ^=) Searching for even-numbered seats...\n";

    for (unsigned int i = 0; i < Vector_Bus_list.size(); ++i) {
        if (Vector_Bus_list[i].Seat % 2 == 0) {  // even seat
            cout << "  ==> (" << i + 1 << ") - "
                 << "Bus name: " << Vector_Bus_list[i].Bus_Name
                 << " | Seat: " << Vector_Bus_list[i].Seat
                 << " | Cost: $" << Vector_Bus_list[i].Cost
                 << " | Status: " << (Vector_Bus_list[i].IsBooked ? "Booked" : "Available")
                 << endl;
            FlagFound = true;
        }
    }

    if (!FlagFound) {
        cout << "  (x) No even-numbered seats found!" << endl;
    }
}
//============================================================================================================================
void Search_odd_seats() {
    bool FlagFound = false;

    cout << "\n  (=^ ^=) Searching for odd-numbered seats...\n";

    for (unsigned int i = 0; i < Vector_Bus_list.size(); ++i) {
        if (Vector_Bus_list[i].Seat % 2 != 0) {  // odd seat
            cout << "  ==> (" << i + 1 << ") - "
                 << "Bus name: " << Vector_Bus_list[i].Bus_Name
                 << "Seat: " << Vector_Bus_list[i].Seat
                 << " | Cost: $" << Vector_Bus_list[i].Cost
                 << " | Status: " << (Vector_Bus_list[i].IsBooked ? "Booked" : "Available")
                 << endl;
            FlagFound = true;
        }
    }

    if (!FlagFound) {
        cout << "  (x) No odd-numbered seats found!" << endl;
    }
}
//============================================================================================================================
void Search_by_cost_and_booking() {
    int search_cost;
    bool search_booking;
    bool FlagFound = false;

    cout << "  (+) Please enter the seat costs, you want to search: ";
    cin >> search_cost;

    if ( cin.fail() == true ){
        cout << "  (!) Please input a valid number for seat cost!"<<endl;
        cin.clear();
        cin.ignore( numeric_limits <streamsize>::max(), '\n');
        return;
    }

    cout << "  (+) Please enter booking status (1 = Booked, 0 = Available), you want to search: ";
    cin >> search_booking;

    if ( cin.fail() == true ){
        cout << "  (!) Please input (1 = Booked, 0 = Available) ONLY!"<<endl;
        cin.clear();
        cin.ignore( numeric_limits <streamsize>::max(), '\n');
        return;
    }

    for (unsigned int i = 0; i < Vector_Bus_list.size(); ++i) {
        if (Vector_Bus_list[i].Cost == search_cost && Vector_Bus_list[i].IsBooked == search_booking) {
            if (!FlagFound) {
                cout << "\n  (=^ ^=) Search results:\n";
            }
            cout << "  ==> (" << i + 1 << ") - "
                 << "Seat: " << Vector_Bus_list[i].Seat
                 << " | Cost: $ " << Vector_Bus_list[i].Cost
                 << " | Status: " << (Vector_Bus_list[i].IsBooked ? "Booked" : "Available")
                 << endl;
            FlagFound = true;
        }
    }
    if (!FlagFound) {
        cout << "  (x) No matching bus reservation found!" << endl;
    }
}
//============================================================================================================================
string Covertstringtoupper(string Originalstring){
    string Upperstring = Originalstring;
    for( int i = 0; i < Upperstring.length(); ++i)
        Upperstring[ i ] = (char) toupper( Upperstring[ i ] );
    return Upperstring;
}
//============================================================================================================================
void Search_by_name_only() {
    string search_name;
    bool FlagFound = false;

    cout << "  (+) Please enter the bus name, you want to search: ";
    cin >> search_name;

    string CovertInputtoupper = Covertstringtoupper(search_name);
    string NameinfileData;

    cout << "  (@) New string upper: "<<CovertInputtoupper<<endl;
    cout << "  (@) Original user input: "<< search_name<< endl;

    for (unsigned int i = 0; i < Vector_Bus_list.size(); ++i) {
        NameinfileData = Covertstringtoupper( Vector_Bus_list[ i ].Bus_Name);
        if (NameinfileData == CovertInputtoupper ) {
            if (!FlagFound) {
                cout << "\n  (=^ ^=) Search results:\n";
            }
            cout << "  ==> (" << i + 1 << ") - "
                 << "Bus name: " << Vector_Bus_list[i].Bus_Name
                 << " | Seat: " << Vector_Bus_list[i].Seat
                 << " | Cost: $ " << Vector_Bus_list[i].Cost
                 << " | Status: " << (Vector_Bus_list[i].IsBooked ? "Booked" : "Available")
                 << endl;
            FlagFound = true;
        }
    }

    if (!FlagFound) {
        cout << "  (x) No matching bus reservation found!" << endl;
    }
}
//============================================================================================================================
void Search_by_cost_only() {
    int search_cost;
    bool FlagFound = false;
    string serch_name;

    cout << "  (+) Please enter the seat costs, you want to search: ";
    cin >> search_cost;

    if ( cin.fail() == true ){
        cout << "  (!) Please input number, ONLY!"<<endl;
        cin.clear();
        cin.ignore( numeric_limits <streamsize>::max(), '\n');
        return;
    }


    // Check if there is any data to search
    if (Vector_Bus_list.empty()) {
        cout << "  (!) No bus reservation data available to search!" << endl;
        return;
    }

    for (unsigned int i = 0; i < Vector_Bus_list.size(); ++i) {
        if (Vector_Bus_list[i].Cost == search_cost) {
            if (!FlagFound) {
                cout << "\n  (=^ ^=) Search results:\n";
            }
            cout << "  ==> (" << i + 1 << ") - "
                 << "Bus name: " << Vector_Bus_list[i].Bus_Name
                 << " | Seat: " << Vector_Bus_list[i].Seat
                 << " | Cost: $ " << Vector_Bus_list[i].Cost
                 << " | Status: " << (Vector_Bus_list[i].IsBooked ? "Booked" : "Available")
                 << endl;
            FlagFound = true;
        }
    }

    if (!FlagFound) {
        cout << "  (x) No matching bus reservation found!" << endl;
    }
}
//============================================================================================================================
void Search_by_booking_only() {
    bool search_booking;
    bool FlagFound = false;
    string serch_name;

    cout << "  (+) Please enter booking status (1 = Booked, 0 = Available), you want to search: ";
    cin >> search_booking;

    if (cin.fail() || (search_booking != 0 && search_booking != 1)) {
        cout << "  (!) Please input (1 = Booked, 0 = Available) ONLY!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    // Check if there is any data to search
    if (Vector_Bus_list.empty()) {
        cout << "  (!) No bus reservation data available to search!" << endl;
        return;
    }

    for (unsigned int i = 0; i < Vector_Bus_list.size(); ++i) {
        if (Vector_Bus_list[i].IsBooked == search_booking) {
            if (!FlagFound) {
                cout << "\n  (=^ ^=) Search results:\n";
            }
            cout << "  ==> (" << i + 1 << ") - "
                 << "Bus name: " << Vector_Bus_list[i].Bus_Name
                 << " | Seat: " << Vector_Bus_list[i].Seat
                 << " | Cost: $ " << Vector_Bus_list[i].Cost
                 << " | Status: " << (Vector_Bus_list[i].IsBooked ? "Booked" : "Available")
                 << endl;
            FlagFound = true;
        }
    }

    if (!FlagFound) {
        cout << "  (!) No matching bus reservation found!" << endl;
    }
}
//============================================================================================================================
void search_bus_reservation() {
    int search_bus_information;
    bool FlagFound = true;

    cout << "\n  (=^ ^=) Please select how you want to search for the bus information:" << endl;
    cout << "  (?) 1 - Search even seats\n"
            "  (?) 2 - Search odd seats\n"
            "  (?) 3 - Search by cost and booking\n"
            "  (?) 4 - Search by bus name only\n"
            "  (?) 5 - Search by cost only\n"
            "  (?) 6 - Search by booking only\n"
            "  (+) Choice: ";

    cin >> search_bus_information;

    // Validate input
    if (cin.fail()) {
        cout << "  (!) Please input a valid number only!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    switch (search_bus_information) {
        case 1:
            Search_even_seats(); FlagFound = true; break;
        case 2:
            Search_odd_seats(); FlagFound = true; break;
        case 3:
            Search_by_cost_and_booking(); FlagFound = true; break;
        case 4:
            Search_by_name_only(); FlagFound = true; break;
        case 5:
            Search_by_cost_only(); FlagFound = true; break;
        case 6:
            Search_by_booking_only(); FlagFound = true; break;
        default:
            cout << "  (!) Invalid choice! Please select a number from 1 to 6." << endl;
            break;
    }

    if (FlagFound) {
        cout << "  (*) Search completed successfully!" << endl;
    } else {
        cout << "  (!) Search could not be performed." << endl;
    }
}

//============================================================================================================================
// Main Menu
int main() {
    int option = 0;
    cout << "  -----------------------------------------------------------------------"<<endl;
    cout << "  |  If you don't want to book ticket this way, you can contact me at:  |\n";
    cout << "  |  1 - Smart : 015-987-654                                            |\n"
          <<"  |  2 - Cellcard : 092-333-444                                         |\n"
          <<"  |  3 - Metfone : 071-456-789                                          |" << endl;
    cout << "  -----------------------------------------------------------------------"<<endl;

    cout << "  -------------------------------------------------------------------------- "<<endl;
    cout << "  |              loading data from file to vector automatically            |"<< endl ;
    Read_Data_from_file_to_vector();

    while (option != -1) {
        cout << "  ------------------------------------------------------"<< "        __|_|______________________________             "<<endl;
        cout << "  |  *****The bus owner's name: HOUR PANHASAL******    |"<< "        /=|-|=========/-----\\=============\\           "<<endl;
        cout << "  |     ======== Bus Reservation Menu ========         |" << "       /==|-|========/---_---\\=============\\          "<<endl;
        cout << "  |  (1). Read seat data from file      / ^ | ^ \\      |"<< "      /===|_|=======/---/^\\---\\=============\\        " << endl;
        cout << "  |  (2). Edit Seat information       ^/  @ : @  \\^    |"<< "     /=============/---/_0_\\---\\=============\\       "<<endl;
        cout << "  |  (3). Delete a seat information  (_|   ___   |_)   |"<< "    /_|_|_|_|_|_|_/_|_|_|_|_|_|_\\_|_|_|_|_|_|_\\          "<<endl;
        cout << "  |  (4). Delete multiple seat (**)     \\  <_>  /      |"<< "     |   _____    | __________  |    _____   |          "<<endl;
        cout << "  |  (5). Add a seat to any position     \\_____/       |"<< "     |  | 0 0 |   | | (=^ ^=) | |   | 0 0 |  |          "<<endl;
        cout << "  |  (6). Add a seat to back position     |   |        |" << "     |  | _^_ |   | | (o-.-o) | |   | _^_ |  |           "<<endl;
        cout << "  |  (7). Add multiple seats  (**)    ____|   |____    |"<< "     |  |_____|   | | (>_0_<) | |   |_____|  |           "<<endl;
        cout << "  |  (8). search bus information     /     \\ /     \\   |"<< "     |____________|_|_//___\\\\_|_|____________|        "<<endl;
        cout << "  |  (-1). Exit                                        |"<< "                                                      "<<endl;
        cout << "  |  (+)  Select option: ==> ";
        cin >> option;
        cout << "  ----------------------------------------------------"<<endl;

        if (cin.fail()) {
            cout << "  (!) Please input number, ONLY!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        switch (option) {
            case 1: Read_Data_from_file(); break;
            case 2: Edit_Data_of_seat(); break;
            case 3: delete_seats(); break;
            case 4: delete_multiple_seats(); break;
            case 5: add_seats_to_any_position(); break;
            case 6: add_seats_to_back_position(); break;
            case 7: add_multiple_seats(); break;
            case 8: search_bus_reservation(); break;
            case -1: cout << "  (BYE) Thanks for using our bus reservation system!\n"; break;
            default: cout << "  (!) Please input a valid option!\n";
        }
    }

    return 0;
}
