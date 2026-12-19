#include <string>
#include <fstream>
#include <iostream>
#include "../src/models/Playlist.h"
#include "../src/data_structures/stackarray.h"
#include "../src/data_structures/stacksll.h"
#include "../src/data_structures/queuesll.h"
#include "../src/data_structures/heap.h"
#include "../src/data_structures/hashmap.h"
#include "../src/data_structures/avltree.h"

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


    cout << "\n\nHeap testing" << endl;
    cout << "\n\nMinHeap testing" << endl;
    MinHeap<Song> h1(4);
    cout << h1.IsEmpty() << endl;
    Song i;
    i = h1.ExtractMin();
    i.Display();
    h1.insert(30, Song("Alvida Alvida", "Nabeel Shaukat Ali", "/path/to/AlvidaAlvida.mp3", "6:10"));
    h1.PeekMin();
    h1.insert(20, Song("Har Baar", "Murtaza Qizilbash & Samar Jafri", "/path/to/HarBaar.mp3", "3:20"));
    h1.insert(20, Song("GalSun", "Sabaat Batin", "/path/to/Galsun.mp3", "2:58"));
    h1.insert(20, Song("Alfaaz", "Hamza Malik & Zain Zohaib", "/path/to/Alfaaz.mp3", "3:15"));
    h1.insert(20, Song("Hum", "Murtaza Qizilbash", "/path/to/Hum.mp3", "3:42"));
    h1.PeekMin();
    h1.ExtractMin();
    i = h1.ExtractMin();
    i.Display();
    h1.insert(40, Song("Khasara", "Abdul Hannan & Samar Jafri", "/path/to/Khasara.mp3", "3:28"));
    h1.insert(35, Song("Jhol", "Maanu & Annural Khalid", "/path/to/Jhol.mp3", "4:25"));
    h1.display();

    cout << "\n:-----------------:" << endl;
    cout << "\n\nMaxHeap testing" << endl;
    MaxHeap<Song> h2(4);
    Song j;
    j = h2.ExtractMax();
    j.Display();
    h2.insert(30, Song("Alvida Alvida", "Nabeel Shaukat Ali", "/path/to/AlvidaAlvida.mp3", "6:10"));
    h2.PeekMax();
    h2.insert(20, Song("Har Baar", "Murtaza Qizilbash & Samar Jafri", "/path/to/HarBaar.mp3", "3:20"));
    h2.insert(50, Song("GalSun", "Sabaat Batin", "/path/to/Galsun.mp3", "2:58"));
    h2.insert(25, Song("Alfaaz", "Hamza Malik & Zain Zohaib", "/path/to/Alfaaz.mp3", "3:15"));
    h2.insert(20, Song("Hum", "Murtaza Qizilbash", "/path/to/Hum.mp3", "3:42"));
    h2.PeekMax();
    h2.display();
    j = h2.ExtractMax();
    j.Display();
    h2.insert(40, Song("Khasara", "Abdul Hannan & Samar Jafri", "/path/to/Khasara.mp3", "3:28"));
    h2.insert(35, Song("Jhol", "Maanu & Annural Khalid", "/path/to/Jhol.mp3", "4:25"));
    h2.display();

    cout << "\n\nHashMap testing" << endl;
    HashMap<Song> hm(7);
    hm.Insert(1, Song("Alvida Alvida", "Nabeel Shaukat Ali", "/path/to/AlvidaAlvida.mp3", "6:10"));
    hm.Insert(2, Song("Har Baar", "Murtaza Qizilbash & Samar Jafri", "/path/to/HarBaar.mp3", "3:20"));
    hm.Insert(3, Song("Jhol", "Maanu & Annural Khalid", "/path/to/Jhol.mp3", "4:25"));
    hm.Insert(4, Song("Tera Mera Hai Pyar", "Ahmed Jehanzeb", "/path/to/TeraMeraHaiPyar.mp3", "3:50"));
    hm.Insert(5, Song("Aadat", "Jal", "/path/to/Aadat.mp3", "4:46"));
    hm.Insert(6, Song("Sajni", "Strings", "/path/to/Sajni.mp3", "4:12"));
    hm.Insert(7, Song("Disco Deewane", "Nazia Hasan", "/path/to/DiscoDeewane.mp3", "3:25", 1));
    hm.Insert(8, Song("GalSun", "Sabaat Batin", "/path/to/Galsun.mp3", "2:58"));
    hm.Insert(9, Song("Alfaaz", "Hamza Malik & Zain Zohaib", "/path/to/Alfaaz.mp3", "3:15"));
    hm.Display();
    hm.Delete(3);
    hm.Delete(5);
    hm.Display();

}