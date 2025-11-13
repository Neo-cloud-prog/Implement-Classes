#pragma once
#include <iostream>
#include <queue>
#include <stack>
#include "clsDate.h"
#include "clsTime.h"
using namespace std;

class clsQueueLine
{
private:
    short _TotalTickets = 0;
    short _AverageServeTime = 0;
    string _Prefix = "";
    class clsTicket
    {
    private:
        short _Number = 0;
        string _Prefix;
        string _TicketTime;
        short _WaitingClients = 0;
        short _AverageServeTime = 0;
        short _ExpectedServeTime = 0;
    public:
        clsTicket(string Prefix, short Number, short WaitingClients, short AverageServeTime)
        {
            _Number = Number;
            _TicketTime = clsDate().ToString() + " - " + clsTime().ToString();
            _Prefix = Prefix;
            _WaitingClients = WaitingClients;
            _AverageServeTime = AverageServeTime;
        }

        string Prefix()
        {
            return _Prefix;
        }
        short Number()
        {
            return _Number;
        }

        string FullNumber()
        {
            return _Prefix + to_string(_Number);
        }

        string TicketTime()
        {
            return _TicketTime;
        }

        short WaitingClients()
        {
            return _WaitingClients;
        }

        short ExpectedServeTime()
        {
            return _AverageServeTime * _WaitingClients;
        }

        void Print()
        {
            cout << "\n\t\t\t  _______________________\n";
            cout << "\n\t\t\t\t    " << FullNumber();
            cout << "\n\n\t\t\t    " << _TicketTime;
            cout << "\n\t\t\t    Wating Clients = " << _WaitingClients;
            cout << "\n\t\t\t      Serve Time In";
            cout << "\n\t\t\t       " << ExpectedServeTime() << " Minutes.";
            cout << "\n\t\t\t  _______________________\n";
        }
    };
public:
    queue<clsTicket> QueueLine;

    clsQueueLine(string Prefix, short AverageServeTime)
    {
        _Prefix = Prefix;
        _TotalTickets = 0;
        _AverageServeTime = AverageServeTime;
    }

    void IssueTicket()
    {
        _TotalTickets++;
        clsTicket Ticket(_Prefix, _TotalTickets, WaitingClients(), _AverageServeTime);
        QueueLine.push(Ticket);
    }

    int WaitingClients()
    {
        return QueueLine.size();
    }

    string WhoIsNext()
    {
        if (QueueLine.empty())
            return "No Clients Left.";
        else
            return QueueLine.front().FullNumber();
    }

    bool ServeNextClient()
    {
        if (QueueLine.empty())
            return false;

        QueueLine.pop();

        return true;
    }

    short ServedClients()
    {
        return _TotalTickets - WaitingClients();
    }

    void PrintInfo()
    {
        cout << "\n\t\t\t _________________________\n";
        cout << "\n\t\t\t\tQueue Info";
        cout << "\n\t\t\t _________________________\n";
        cout << "\n\t\t\t    Prefix   = " << _Prefix;
        cout << "\n\t\t\t    Total Tickets   = " << _TotalTickets;
        cout << "\n\t\t\t    Served Clients  = " << ServedClients();
        cout << "\n\t\t\t    Wating Clients  = " << WaitingClients();
        ;
        cout << "\n\t\t\t _________________________\n";
        cout << "\n";
    }

    void PrintTicketsLineRTL()
    {
        if (QueueLine.empty())
            cout << "\n\t\tTickets: No Tickets.";
        else
            cout << "\n\t\tTickets: ";

        // we copy the queue in order not to lose the original
        queue<clsTicket> TempQueueLine = QueueLine;

        while (!TempQueueLine.empty())
        {
            clsTicket Ticket = TempQueueLine.front();

            cout << " " << Ticket.FullNumber() << " <-- ";

            TempQueueLine.pop();
        }

        cout << "\n";
    }

    void PrintTicketsLineLTR()
    {
        if (QueueLine.empty())
            cout << "\n\t\tTickets: No Tickets.";
        else
            cout << "\n\t\tTickets: ";

        // we copy the queue in order not to lose the original
        queue<clsTicket> TempQueueLine = QueueLine;
        stack<clsTicket> TempStackLine;

        while (!TempQueueLine.empty())
        {
            TempStackLine.push(TempQueueLine.front());
            TempQueueLine.pop();
        }

        while (!TempStackLine.empty())
        {
            clsTicket Ticket = TempStackLine.top();

            cout << " " << Ticket.FullNumber() << " --> ";

            TempStackLine.pop();
        }
        cout << "\n";
    }

    void PrintAllTickets()
    {
        cout << "\n\n\t\t\t       ---Tickets---";

        if (QueueLine.empty())
            cout << "\n\n\t\t\t     ---No Tickets---\n";

        // we copy the queue in order not to lose the original
        queue<clsTicket> TempQueueLine = QueueLine;

        while (!TempQueueLine.empty())
        {
            TempQueueLine.front().Print();
            TempQueueLine.pop();
        }
    }
};

/*
class clsQueueLine
{
private:
    class clsTicket
    {
    private:
        string _Date = clsDate().ToString() + " - " + clsTime().ToString();
        string _PrefixWithNumber = "";
        short _WaitingClients = 0;
        short _ServedTime = 0;
    public:
        clsTicket(string PrefixWithNumber, short WaitingClients, short ServedTime)
        {
            _PrefixWithNumber = PrefixWithNumber;
            _WaitingClients = WaitingClients;
            _ServedTime = ServedTime;
        }
        void PrefixWithNumber(string PrefixWithNumber)
        {
            _PrefixWithNumber = PrefixWithNumber;
        }
        string PrefixWithNumber()
        {
            return _PrefixWithNumber;
        }
        string Date()
        {
            return _Date;
        }
        void WaitingClients(short WaitingClients)
        {
            _WaitingClients = WaitingClients;
        }
        short WaitingClients()
        {
            return _WaitingClients;
        }
        void ServedTime(short ServedTime)
        {
            _ServedTime = ServedTime;
        }
        short ServedTime()
        {
            return _ServedTime;
        }
        void Print()
        {
            cout << _PrefixWithNumber << endl;
            cout << _Date << endl;
            cout << "Waiting Clients: " << _WaitingClients << endl;
            cout << "Served Time In "<< _ServedTime << " Minutes\n\n";
        }
    };
    queue<clsTicket> TicketQueue;
    string _Prefix = "";
    short _ExpectedServiceTime = 0;
    short _TotalTickets = 0;
    short _ServedCilents = 0;
    short _WaitingClients = 0;
public:
    clsQueueLine(string Prefix, short ExpectedServiceTime)
    {
        _Prefix = Prefix;
        _ExpectedServiceTime = ExpectedServiceTime;
    }
    void IssueTicket()
    {
        _TotalTickets++;
        TicketQueue.push(clsTicket(_Prefix + to_string(_TotalTickets), _WaitingClients, _ExpectedServiceTime * _WaitingClients));
        _WaitingClients++;
    }
    void PrintInfo()
    {
        cout << "\nQueue Info\n";
        cout << "Prefix                 : " << _Prefix << endl;
        cout << "Total Tickets          : " << _TotalTickets << endl;
        cout << "Served Cilents         : " << _ServedCilents << endl;
        cout << "Waiting Clients        : " << _WaitingClients << endl;
    }
    void PrintTicketsLineRTL()
    {
        cout << "Tickets: ";
        queue<clsTicket> Temp = TicketQueue;
        while (!Temp.empty())
        {
           cout << Temp.front().PrefixWithNumber() << " <-- ";
           Temp.pop();
        }
        cout << "\n";
    }
    void PrintTicketsLineLTR()
    {
        cout << "Tickets: ";
        queue<clsTicket> TempQueue = TicketQueue;
        stack<string> TempStack;
        while (!TempQueue.empty())
        {
           TempStack.push(TempQueue.front().PrefixWithNumber());
           TempQueue.pop();
        }
        while (!TempStack.empty())
        {
            cout << TempStack.top() << " --> ";
           TempStack.pop();
        }
        cout << "\n";
    }
    void PrintAllTickets()
    {
        cout << "\n------Tickets-------\n";
        queue<clsTicket> Temp = TicketQueue;
        while (!Temp.empty())
        {
           Temp.front().Print();
           Temp.pop();
        }
    }
    void ServeNextClient()
    {
        _ServedCilents++;
        _WaitingClients--;
        TicketQueue.pop();
        queue<clsTicket> Temp = TicketQueue;
        queue<clsTicket> NewQueue;
        while (!Temp.empty())
        {
           Temp.front().WaitingClients(Temp.front().WaitingClients() - 1);
           Temp.front().ServedTime(Temp.front().ServedTime() - _ExpectedServiceTime);
           NewQueue.push(Temp.front());
           Temp.pop();
        }
        TicketQueue = NewQueue;
    }
};
*/