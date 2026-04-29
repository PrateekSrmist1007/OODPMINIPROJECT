#include <iostream>
#include <string>
#include <vector>
#include <ctime>
using namespace std;

// ── TICKET CLASS ───────────────────────────────────────────────
class Ticket
{
public:
    string ticketID;
    string flightNo;
    string dateTime;

    Ticket(string id, string fn, string dt)
    {
        ticketID = id;
        flightNo = fn;
        dateTime = dt;
    }
};

// ── FLIGHT CLASS ───────────────────────────────────────────────
class Flight
{
private:
    string flightNo, from, to;
    int totalSeats, bookedSeats;
    float price;

public:
    Flight(string fn, string f, string t, int seats, float p)
    {
        flightNo = fn;
        from = f;
        to = t;
        totalSeats = seats;
        bookedSeats = 0;
        price = p;
    }

    string getFlightNo() { return flightNo; }
    string getFrom() { return from; }
    string getTo() { return to; }
    float getPrice() { return price; }
    int getAvailable() { return totalSeats - bookedSeats; }

    bool bookSeat()
    {
        if (bookedSeats < totalSeats)
        {
            bookedSeats++;
            return true;
        }
        return false;
    }

    bool cancelSeat()
    {
        if (bookedSeats > 0)
        {
            bookedSeats--;
            return true;
        }
        return false;
    }

    void display()
    {
        cout << "[" << flightNo << "] "
             << from << " -> " << to
             << " | Rs." << price
             << " | Seats: " << getAvailable() << "\n";
    }
};

// ── PASSENGER CLASS ────────────────────────────────────────────
class Passenger
{
private:
    string name;
    vector<Ticket> tickets;

public:
    Passenger(string n)
    {
        name = n;
    }

    string getName() { return name; }

    string getCurrentTime()
    {
        time_t now = time(0);
        string dt = ctime(&now);
        dt.pop_back(); // remove newline
        return dt;
    }

    string generateTicketID(int count)
    {
        return "T" + to_string(1000 + count);
    }

    void book(Flight &f)
    {
        if (!f.bookSeat())
        {
            cout << "No seats available!\n";
            return;
        }

        string id = generateTicketID(tickets.size());
        string dt = getCurrentTime();

        tickets.push_back(Ticket(id, f.getFlightNo(), dt));

        cout << "Booking successful!\n";
        cout << "Ticket ID: " << id << "\n";
        cout << "Flight: " << f.getFlightNo() << "\n";
        cout << "Time: " << dt << "\n";
    }

    void cancel(string ticketID, vector<Flight> &flights)
    {
        for (int i = 0; i < tickets.size(); i++)
        {
            if (tickets[i].ticketID == ticketID)
            {

                // find flight and cancel seat
                for (auto &f : flights)
                {
                    if (f.getFlightNo() == tickets[i].flightNo)
                    {
                        f.cancelSeat();
                    }
                }

                tickets.erase(tickets.begin() + i);
                cout << "Ticket cancelled successfully\n";
                return;
            }
        }
        cout << "Ticket not found\n";
    }

    void showTickets()
    {
        if (tickets.empty())
        {
            cout << "No bookings\n";
            return;
        }

        for (auto &t : tickets)
        {
            cout << "Ticket ID: " << t.ticketID
                 << " | Flight: " << t.flightNo
                 << " | Time: " << t.dateTime << "\n";
        }
    }
};

// ── SEARCH FUNCTION ────────────────────────────────────────────
void searchFlights(vector<Flight> &flights, string from, string to)
{
    bool found = false;
    for (auto &f : flights)
    {
        if (f.getFrom() == from && f.getTo() == to)
        {
            f.display();
            found = true;
        }
    }
    if (!found)
        cout << "No matching flights\n";
}

// ── MAIN ───────────────────────────────────────────────────────
int main()
{

    vector<Flight> flights = {
        Flight("AI-101", "Chennai", "Mumbai", 50, 4500),
        Flight("6E-202", "Chennai", "Delhi", 60, 5200),
        Flight("SG-303", "Mumbai", "Bangalore", 40, 3800)};

    vector<Passenger> passengers = {
        Passenger("Prateek"),
        Passenger("Praveen"),
        Passenger("Ayush\n")};

    int choice;

    do
    {
        cout << "\nSelect Passenger:\n";
        for (int i = 0; i < passengers.size(); i++)
        {
            cout << i + 1 << ". " << passengers[i].getName() << "\n";
        }

        int pIndex;
        cin >> pIndex;
        Passenger &p = passengers[pIndex - 1];

        cout << "\n1. View Flights\n";
        cout << "2. Search Flights\n";
        cout << "3. Book Flight\n";
        cout << "4. Cancel Ticket\n";
        cout << "5. My Tickets\n";
        cout << "6. Exit\n\n";
        cin >> choice;

        if (choice == 1)
        {
            for (auto &f : flights)
                f.display();
        }

        else if (choice == 2)
        {
            string from, to;
            cout << "\nEnter source: ";
            cin >> from;
            cout << "Enter destination: ";
            cin >> to;
            searchFlights(flights, from, to);
        }

        else if (choice == 3)
        {
            for (int i = 0; i < flights.size(); i++)
            {
                cout << i + 1 << ". ";
                flights[i].display();
            }
            int n;
            cin >> n;
            if (n >= 1 && n <= flights.size())
                p.book(flights[n - 1]);
        }

        else if (choice == 4)
        {
            string id;
            cout << "Enter Ticket ID: ";
            cin >> id;
            p.cancel(id, flights);
        }

        else if (choice == 5)
        {
            p.showTickets();
        }

    } while (choice != 6);

    cout << "Thank you!\n";
    return 0;
}