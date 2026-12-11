/**
Project Code Starts here
***/
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

#ifdef _WIN32
#define PAUSE system("pause")
#else
#define PAUSE system("read -p 'Press any key to continue...' var")
#endif

using namespace std;

// === DO NOT MODIFY PROTOTYPES, CONSTANTS, STRUCT, OR PROVIDED FUNCTIONS ===
void create_user();
bool login();
void main_menu();

void classify(float *, char *, float [], int);
void create_station();
void add_day();
void display_stations();
void display_station();
void delete_station();
void save_stations();
void load_stations();

const int MAX_STATIONS = 100;
const int MAX_PASSWORD_LENGTH = 20;
const int MAX_NAME_LENGTH = 50;
const int MAX_DAYS = 7;
const int NUM_READINGS = 4;

// Index of each reading inside a day
const int TEMP = 0;      // temperature, degrees Celsius
const int HUMIDITY = 1;  // relative humidity, %
const int WIND = 2;      // wind speed, km/h
const int CLOUD = 3;     // cloud cover, %

// Valid range of each reading (same order as the indexes above)
const float MIN_READING[NUM_READINGS] = { -50.0, 0.0, 0.0, 0.0 };
const float MAX_READING[NUM_READINGS] = { 60.0, 100.0, 200.0, 100.0 };

// Constants used by classify()
const float IDEAL_TEMP = 22.0;
const float HUMID_LIMIT = 60.0;
const float EXTREME_LOW = -10.0;
const float EXTREME_HIGH = 45.0;
const float WINDY_LIMIT = 40.0;
const float RAIN_CLOUD = 70.0;
const float RAIN_HUMIDITY = 80.0;
const float CLOUDY_LIMIT = 40.0;

struct Station
{
    int id;
    char city[MAX_NAME_LENGTH];
    int day_count;
    float readings[MAX_DAYS][NUM_READINGS]; // row = day, column = reading
    float comfort[MAX_DAYS];                // comfort score of each day (0..100)
    char condition[MAX_DAYS];               // condition letter of each day
};

Station stations[MAX_STATIONS];
int station_count = 0;

string username = "admin";
string password = "admin123";

int main()
{
    create_user();
    if (login())
    {
        load_stations();
        main_menu();
        save_stations();
    }
    return 0;
}

void create_user()
{
    ifstream user_name_file_check("user_name.txt");
    ifstream pass_file_check("pass.txt");

    if (!user_name_file_check.is_open() || !pass_file_check.is_open())
    {
        ofstream user_name_file("user_name.txt");
        user_name_file << username;
        user_name_file.close();

        ofstream pass_file("pass.txt");
        pass_file << password;
        pass_file.close();

        cout << "Default credentials are stored in user_name.txt and pass.txt.\n";
    }
    else
    {
        cout << "Credential files already exist. Skipping creation.\n";
    }

    user_name_file_check.close();
    pass_file_check.close();
}

bool login()
{
    string input_username;
    string input_password;

    cout << "Enter username: ";
    getline(cin, input_username);
    cout << "Enter password: ";
    getline(cin, input_password);

    string file_username;
    string file_password;

    ifstream user_file("user_name.txt");
    ifstream pass_file("pass.txt");

    if (user_file.is_open())
    {
        getline(user_file, file_username);
        user_file.close();
    }

    if (pass_file.is_open())
    {
        getline(pass_file, file_password);
        pass_file.close();
    }

    if (input_username == file_username && input_password == file_password)
    {
        cout << "\nLogin successful.\n";
        return true;
    }

    cout << "Invalid login! Wanna try again? (Y/n): ";
    char x;
    cin >> x;
    cin.ignore();

    if (x == 'y' || x == 'Y')
        return login();

    cout << "\nLogin failed.\n";
    return false;
}

void main_menu()
{
    string choice;
    do
    {
        cout << "\n----- Weather Station-----\n";
        cout << "1. Create Station\n";
        cout << "2. Add Day Reading\n";
        cout << "3. Display All Stations\n";
        cout << "4. Display Specific Station\n";
        cout << "5. Delete Station\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == "1")
            create_station();
        else if (choice == "2")
            add_day();
        else if (choice == "3")
            display_stations();
        else if (choice == "4")
            display_station();
        else if (choice == "5")
            delete_station();
        else if (choice == "6")
            cout << "Exiting..." << endl;
        else
            cout << "Invalid choice! Enter a number from 1 to 6." << endl;
    } while (choice != "6");
}

// === PROJECT FUNCTIONS (PART 2) ===


void classify(float *comfort, char *condition, float readings[], int num_readings)
{
    *comfort = 100;

    if (readings[TEMP] >= IDEAL_TEMP)
        *comfort = *comfort - (readings[TEMP] - IDEAL_TEMP);
    else
        *comfort = *comfort - (IDEAL_TEMP - readings[TEMP]);

    *comfort = *comfort - readings[WIND] / 2;

    if (readings[HUMIDITY] > HUMID_LIMIT)
        *comfort = *comfort - (readings[HUMIDITY] - HUMID_LIMIT);

    if (*comfort < 0)
        *comfort = 0;

    if (readings[TEMP] < EXTREME_LOW || readings[TEMP] > EXTREME_HIGH)
        *condition = 'X';
    else if (readings[WIND] > WINDY_LIMIT)
        *condition = 'W';
    else if (readings[CLOUD] > RAIN_CLOUD && readings[HUMIDITY] > RAIN_HUMIDITY)
        *condition = 'R';
    else if (readings[CLOUD] > CLOUDY_LIMIT)
        *condition = 'C';
    else
        *condition = 'S';
}
//-------------------------------------------------------------------------------

void create_station()
{     
  if (station_count >= MAX_STATIONS)
{
    cout << "Maximum number of stations reached. Cannot add another station." << endl;
    PAUSE;
    return;
}

  Station s ;
  int id ;

  while (true)
{
    while (true)
    {
       cout << "Enter station ID: ";
       if (cin >> id)
        {
            break;
        }
       cout << "Error: please enter a whole number." << endl;
       cin.clear();
       cin.ignore(10000, '\n');
    }
    bool duplicate = false;
    for (int i = 0; i < station_count; i++)
    {
        if (stations[i].id == id)
        {
            duplicate = true;
            break;
        }
    }
    if (!duplicate)
    {
        break;
    }

    cout << "Error: this ID already exists. Enter a unique ID." << endl;
}

  s.id = id;

  cin.ignore(10000, '\n');
  cout << "Enter city name (maximum 49 letters ) : ";
  cin.getline(s.city, MAX_NAME_LENGTH);
  if (cin.fail()) 
  {
     cin.clear();
     cin.ignore(10000, '\n');
  }

  cout << "Enter the readings of day 1:" << endl;
  const char *names[NUM_READINGS] = 
    {
    "Temperature (C)",
    "Humidity (%)",
    "Wind speed (km/h)",
    "Cloud cover (%)"
    };

  for (int i = 0; i < NUM_READINGS; i++)
  {
     while (true)
    {
        cout << names[i] << " [" << MIN_READING[i] << " to " << MAX_READING[i] << "]: ";
        if (cin >> s.readings[0][i] && s.readings[0][i] >= MIN_READING[i] && s.readings[0][i] <= MAX_READING[i])
        {
            break;
        }
        cout << "Error: value must be a number between " << MIN_READING[i] << " and " << MAX_READING[i] << "." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
  }

  classify(&s.comfort[0], &s.condition[0], s.readings[0], NUM_READINGS);
  s.day_count = 1;

  stations[station_count] = s;
  station_count++;
  cout << "Station created successfully." << endl;

    PAUSE;
}
//-------------------------------------------------------------------------------
void add_day()
{
    int id;
    cout << "Enter station ID: ";
    cin >> id;

    for (int i = 0; i < station_count; i++)
    {
        if (stations[i].id == id)
        {
            if (stations[i].day_count >= MAX_DAYS)
            {
                cout << "Station is full.\n";
                PAUSE;
                return;
            }

            for (int j = 0; j < NUM_READINGS; j++)
            {
                if (j == TEMP)
                    cout << "Enter temperature: ";
                else if (j == HUMIDITY)
                    cout << "Enter humidity: ";
                else if (j == WIND)
                    cout << "Enter wind speed: ";
                else if (j == CLOUD)
                    cout << "Enter cloud cover: ";

                cin >> stations[i].readings[stations[i].day_count][j];

                while (stations[i].readings[stations[i].day_count][j] < MIN_READING[j] ||
                       stations[i].readings[stations[i].day_count][j] > MAX_READING[j])
                {
                    cout << "Invalid reading. Enter a value from " << MIN_READING[j]
                         << " to " << MAX_READING[j] << ": ";
                    cin >> stations[i].readings[stations[i].day_count][j];
                }
            }

            classify(&stations[i].comfort[stations[i].day_count],
                     &stations[i].condition[stations[i].day_count],
                     stations[i].readings[stations[i].day_count], NUM_READINGS);

            stations[i].day_count++;
            PAUSE;
            return;
        }
    }

    cout << "Station not found.\n";
 
    PAUSE;
}
//-------------------------------------------------------------------------------
void display_stations()
{
   if (station_count == 0)
   {
     cout << "No stations available to display.\n";
     PAUSE;
     return;
   }
   cout << "\n========== All Stations ==========\n"; 

   for (int i = 0; i < station_count; i++)
   {
     int last_day = stations[i].day_count - 1;
     cout << "ID: " << stations[i].id
     << " | City: " << stations[i].city
     << " | Days Recorded: " << stations[i].day_count
     << " | Latest Comfort: " << stations[i].comfort[last_day]
     << " | Latest Condition: " << stations[i].condition[last_day] << "\n";
   }
   cout << "==============================\n"; 
   PAUSE; 
}

void display_station()
{
   int target_id;
   cout << "Enter station ID: ";
   cin >> target_id;
   
   int index = -1;
   for (int i = 0; i < station_count; i++)
   {
     if (stations[i].id == target_id) 
        { index = i;
          break; }
   }

   if (index == -1)
      { cout << "Station not found.\n";
        PAUSE;
        return; }

   cout << "\n--- Station Details ---\n"; 
   cout << "Station ID: " << stations[index].id << "\n";
   cout << "City: " << stations[index].city << "\n";
   cout << "Recorded Days (" << stations[index].day_count << "):\n";

   for (int d = 0; d < stations[index].day_count; d++)
    {
      cout << "Day " << (d + 1) << ": " << "Temp = " << stations[index].readings[d][TEMP] << " C," << endl;  
      cout << "Humidity = " << stations[index].readings[d][HUMIDITY] << " %, " << endl; 
      cout << "Wind = " << stations[index].readings[d][WIND] << " km/h, " << endl;
      cout << "Cloud = " << stations[index].readings[d][CLOUD] << " %, " << endl; 
      cout << "Comfort = " << stations[index].comfort[d] << ", " << endl; 
      cout << "Condition = " << stations[index].condition[d] << "\n";
    }
    PAUSE;
}
//-------------------------------------------------------------------------------
void delete_station()
{

    int id;
    cout << "Enter station ID to delete: ";
    cin >> id;

    int index = -1;

    for (int i = 0; i < station_count; i++)
    {
        if (stations[i].id == id)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        cout << "Station not found!" << endl;
    }
    else
    {
        for (int i = index; i < station_count - 1; i++)
        {
            stations[i] = stations[i + 1];
        }

        station_count--;

        cout << "Station deleted successfully!" << endl;
    }

    PAUSE;

}
//-------------------------------------------------------------------------------
void save_stations()
{
    ofstream outFile("stations.dat", ios::binary);

    if (!outFile)
    {
        cout << "Error: Could not open stations.dat for saving.\n";
        return;
    }

    outFile.write(reinterpret_cast<char*>(&station_count), sizeof(station_count));

    if (station_count > 0)
    {
        outFile.write(reinterpret_cast<char*>(stations), sizeof(Station) * station_count);
    }

    if (!outFile)
    {
        cout << "Error: Failed to write station data to stations.dat.\n";
    }

    outFile.close();
}

void load_stations()
{
    ifstream inFile("stations.dat", ios::binary);

    if (!inFile)
    {
        return;
    }

    int temp_count = 0;
    inFile.read(reinterpret_cast<char*>(&temp_count), sizeof(temp_count));

    if (!inFile || temp_count < 0 || temp_count > MAX_STATIONS)
    {
        inFile.close();
        return;
    }

    if (temp_count > 0)
    {
        inFile.read(reinterpret_cast<char*>(stations), sizeof(Station) * temp_count);

        if (!inFile)
        {
            inFile.close();
            return;
        }
    }

    station_count = temp_count;
    inFile.close();
}

/********************************************
Project Code Ends here
********************************************/
