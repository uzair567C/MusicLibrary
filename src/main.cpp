#include <string>
#include <fstream>
#include <iostream>
#include "models/Playlist.h"
#include "data_structures/stackarray.h"
#include "data_structures/stacksll.h"
#include "data_structures/queuesll.h"

using namespace std;

int main()
{
    cout << "StackSLL testing" << endl;
    StackSLL<Song> pls;
    pls.Push(Song("GalSun", "Sabaat Batin", "/path/to/Galsun.mp3", "2:58"));
    pls.Push(Song("Alfaaz", "Hamza Malik & Zain Zohaib", "/path/to/Alfaaz.mp3", "3:15"));
    pls.Push(Song("Hum", "Murtaza Qizilbash", "/path/to/Hum.mp3", "3:42"));
    pls.Top().Display();
    pls.Push(Song("Khasara", "Abdul Hannan & Samar Jafri", "/path/to/Khasara.mp3", "3:28"));
    pls.Push(Song("Alvida Alvida", "Nabeel Shaukat Ali", "/path/to/AlvidaAlvida.mp3", "6:10"));
    pls.Push(Song("Har Baar", "Murtaza Qizilbash & Samar Jafri", "/path/to/HarBaar.mp3", "3:20"));
    pls.Push(Song("Jhol", "Maanu & Annural Khalid", "/path/to/Jhol.mp3", "4:25"));
    pls.Push(Song("Tera Mera Hai Pyar", "Ahmed Jehanzeb", "/path/to/TeraMeraHaiPyar.mp3", "3:50"));
    pls.Push(Song("Aadat", "Jal", "/path/to/Aadat.mp3", "4:46"));
    pls.Push(Song("Sajni", "Strings", "/path/to/Sajni.mp3", "4:12"));
    pls.Top().Display();
    pls.Push(Song("Disco Deewane", "Nazia Hasan", "/path/to/DiscoDeewane.mp3", "3:25", 1));
    while (!pls.IsEmpty())
    {
        cout << "Stack Size: " << pls.GetSize() << endl;
        pls.Top().Display();
        pls.Pop();
    }
    pls.Top().Display();
    pls.Push(Song("Alvida Alvida", "Nabeel Shaukat Ali", "/path/to/AlvidaAlvida.mp3", "6:10"));
    pls.Push(Song("Har Baar", "Murtaza Qizilbash & Samar Jafri", "/path/to/HarBaar.mp3", "3:20"));
    pls.Push(Song("Jhol", "Maanu & Annural Khalid", "/path/to/Jhol.mp3", "4:25"));
    pls.Push(Song("Tera Mera Hai Pyar", "Ahmed Jehanzeb", "/path/to/TeraMeraHaiPyar.mp3", "3:50"));
    pls.Push(Song("Aadat", "Jal", "/path/to/Aadat.mp3", "4:46"));
    while (!pls.IsEmpty())
    {
        cout << "Stack Size: " << pls.GetSize() << endl;
        pls.Top().Display();
        pls.Pop();
    }

    cout << "\n\nStackArray testing" << endl;
    StackArray<Song> pls1(10);
    pls1.Push(Song("GalSun", "Sabaat Batin", "/path/to/Galsun.mp3", "2:58"));
    pls1.Push(Song("Alfaaz", "Hamza Malik & Zain Zohaib", "/path/to/Alfaaz.mp3", "3:15"));
    pls1.Push(Song("Hum", "Murtaza Qizilbash", "/path/to/Hum.mp3", "3:42"));
    pls1.Peek().Display();
    pls1.Push(Song("Khasara", "Abdul Hannan & Samar Jafri", "/path/to/Khasara.mp3", "3:28"));
    pls1.Push(Song("Alvida Alvida", "Nabeel Shaukat Ali", "/path/to/AlvidaAlvida.mp3", "6:10"));
    pls1.Push(Song("Har Baar", "Murtaza Qizilbash & Samar Jafri", "/path/to/HarBaar.mp3", "3:20"));
    pls1.Push(Song("Jhol", "Maanu & Annural Khalid", "/path/to/Jhol.mp3", "4:25"));
    pls1.Push(Song("Tera Mera Hai Pyar", "Ahmed Jehanzeb", "/path/to/TeraMeraHaiPyar.mp3", "3:50"));
    pls1.Push(Song("Aadat", "Jal", "/path/to/Aadat.mp3", "4:46"));
    pls1.Push(Song("Sajni", "Strings", "/path/to/Sajni.mp3", "4:12"));
    pls1.Peek().Display();
    pls1.Push(Song("Disco Deewane", "Nazia Hasan", "/path/to/DiscoDeewane.mp3", "3:25", 1));
    while (!pls1.IsEmpty())
    {
        cout << "Stack Size: " << pls1.GetSize() << endl;
        pls1.Peek().Display();
        pls1.Pop();
    }
    pls1.Peek().Display();
    pls1.Push(Song("Alvida Alvida", "Nabeel Shaukat Ali", "/path/to/AlvidaAlvida.mp3", "6:10"));
    pls1.Push(Song("Har Baar", "Murtaza Qizilbash & Samar Jafri", "/path/to/HarBaar.mp3", "3:20"));
    pls1.Push(Song("Jhol", "Maanu & Annural Khalid", "/path/to/Jhol.mp3", "4:25"));
    pls1.Push(Song("Tera Mera Hai Pyar", "Ahmed Jehanzeb", "/path/to/TeraMeraHaiPyar.mp3", "3:50"));
    pls1.Push(Song("Aadat", "Jal", "/path/to/Aadat.mp3", "4:46"));
    while (!pls1.IsEmpty())
    {
        cout << "Stack Size: " << pls1.GetSize() << endl;
        pls1.Peek().Display();
        pls1.Pop();
    }

    cout << "\n\nQueueSLL testing" << endl;
    QueueSLL<Song> pls2;
    pls2.EnQueue(Song("GalSun", "Sabaat Batin", "/path/to/Galsun.mp3", "2:58"));
    pls2.EnQueue(Song("Alfaaz", "Hamza Malik & Zain Zohaib", "/path/to/Alfaaz.mp3", "3:15"));
    pls2.EnQueue(Song("Hum", "Murtaza Qizilbash", "/path/to/Hum.mp3", "3:42"));
    pls2.Peek().Display();
    pls2.EnQueue(Song("Khasara", "Abdul Hannan & Samar Jafri", "/path/to/Khasara.mp3", "3:28"));
    pls2.EnQueue(Song("Alvida Alvida", "Nabeel Shaukat Ali", "/path/to/AlvidaAlvida.mp3", "6:10"));
    pls2.EnQueue(Song("Har Baar", "Murtaza Qizilbash & Samar Jafri", "/path/to/HarBaar.mp3", "3:20"));
    pls2.EnQueue(Song("Jhol", "Maanu & Annural Khalid", "/path/to/Jhol.mp3", "4:25"));
    pls2.EnQueue(Song("Tera Mera Hai Pyar", "Ahmed Jehanzeb", "/path/to/TeraMeraHaiPyar.mp3", "3:50"));
    pls2.EnQueue(Song("Aadat", "Jal", "/path/to/Aadat.mp3", "4:46"));
    pls2.EnQueue(Song("Sajni", "Strings", "/path/to/Sajni.mp3", "4:12"));
    pls2.Peek().Display();
    pls2.EnQueue(Song("Disco Deewane", "Nazia Hasan", "/path/to/DiscoDeewane.mp3", "3:25", 1));
    while (!pls2.IsEmpty())
    {
        cout << "Queue Size: " << pls2.GetSize() << endl;
        pls2.Peek().Display();
        pls2.DeQueue();
    }
    pls2.Peek().Display();
    pls2.EnQueue(Song("Alvida Alvida", "Nabeel Shaukat Ali", "/path/to/AlvidaAlvida.mp3", "6:10"));
    pls2.EnQueue(Song("Har Baar", "Murtaza Qizilbash & Samar Jafri", "/path/to/HarBaar.mp3", "3:20"));
    pls2.EnQueue(Song("Jhol", "Maanu & Annural Khalid", "/path/to/Jhol.mp3", "4:25"));
    pls2.EnQueue(Song("Tera Mera Hai Pyar", "Ahmed Jehanzeb", "/path/to/TeraMeraHaiPyar.mp3", "3:50"));
    pls2.Reverse();
    pls2.EnQueue(Song("Aadat", "Jal", "/path/to/Aadat.mp3", "4:46"));
    while (!pls2.IsEmpty())
    {
        cout << "Queue Size: " << pls2.GetSize() << endl;
        pls2.Peek().Display();
        pls2.DeQueue();
    }
}