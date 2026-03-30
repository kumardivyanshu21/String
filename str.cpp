#include<cstring>
#include<iostream>
using namespace std;
//included strlen and strcpy to calculate length and copy the string
class Mystring
{
    private:
    char* text;
    unsigned length;
    public:
    //default constructor
    Mystring()
    {
        text=new char[1];//so that we dont need to check if text is null or not
        length=0;
        text[0]='\0';
    }
    //parametrized constructor
    Mystring(const  char* incomingtext)
    {
          length=strlen(incomingtext);
          text=new char[length +1];
          strcpy(text , incomingtext);
    }
    //destructor
    ~Mystring()
    {
        delete[] text;//freeing the memory
    }
//copy constructor
//copying the string to a new string object ie creating new string as cpy
Mystring(const Mystring& source)
{
    length=source.length;
    text=new char [length+1];
    strcpy(text,source.text);
}
//copy assignment operator// copying the existing string to other existing string object
Mystring& operator=(const Mystring& source)//lvalue reference
{
    if(this==&source)//apple=apple
    {
        return *this;
    }
    delete [] text;
    length =source.length;
    text=new char[length +1];
    strcpy(text ,source.text);
    return *this;//pointer to the  current object
}
//implementing the move constructor
Mystring(Mystring&& source)
{
    length=source.length;
    text=source.text;
    source.length=0;
    source.text=nullptr;
}
//implementing move assignment operator
Mystring& operator=(Mystring&& source)//rvalue reference
{
    if(this ==&source)
    {
        return *this;
    }
    delete[] text;
    length=source.length;
    text=source.text;
    source.length=0;
    source.text=nullptr;
    return *this;
}
//implementing the append function
void append(const char* extra)
{
    unsigned newlength=length+strlen(extra);
    char *newtext=new char[newlength+1];
    strcpy(newtext, text);
    strcat(newtext, extra);
    delete [] text;
    text=newtext;
    length=newlength;
}
//implementing the insert function
void insert(unsigned index, const char* extra)
{
    if(index>length)
    return;
    unsigned extralength=strlen(extra);
    unsigned newlength=length+extralength;
    char *newtext=new char[newlength +1];
    //left half of or string
    for(unsigned i=0; i<index;i++)
    {
        newtext[i]=text[i];
    }
    //the new extra word
    for(unsigned i=0;i<extralength;i++)
    {
        newtext[index+i]=extra[i];
    }
    //right half of our old string
    for(unsigned i=index;i<length;i++)
    {
        newtext[i+extralength]=text[i];
    }
    newtext[newlength]='\0';
    delete[] text;
    text=newtext;
    length=newlength;
}
//implementing the substring function
Mystring substr(unsigned start, unsigned letter)
{
    if(start>=length)//start past end of our string
    return Mystring("");
    if(start+letter>length)//if the letters we want to extract are more than the remaining letters
    letter=length-start;
    char *temparr=new char[letter +1];
    for(unsigned i=0;i<letter;i++)//fill the temparr with the letters we want to extract
    {
        temparr[i]=text[start+i];
    }
    temparr[letter]='\0';
    Mystring final(temparr);
    delete[] temparr;
    return  final;
}
//implementing the display function
//overloading the << operator to display  the string
friend std::ostream& operator<<(std::ostream& os, const Mystring& obj)
{
    os<<obj.text;
    return os;
}
//implementing the clear function
void clear()
{
    delete[] text;//freeing the memory
    text=new char[1];//to avoid the conflict with the default constructor and display fn
    text[0]='\0';
    length=0;
}
};
//implementing the main function
int main()
{
    //parametrized constructor
    Mystring s1("hello");
    std::cout<<"initial s1:"<<s1<<endl;
    //append function
    s1.append("world");
    std::cout<<"after append:"<<s1<<endl;
    //substring function
    Mystring s2=s1.substr(5,5);
    std::cout<<"extracted s2:"<<s2<<std::endl;
    //copy assignment operator
    Mystring s3;
    s3=s2;
    std::cout<<"copied s3:"<<s3<<endl;
    //insert function
    s1.insert(5, "beautiful");
    std::cout<<"after insert:"<<s1<<endl;
    //copy constructor
    Mystring s4=s1;
    std::cout<<"copied s4:"<<s4<<endl;
    //move constructor
    Mystring s5(Mystring ("Ghost string"));
    std::cout<<"moved s5:"<<s5<<endl;
    //move assignment operator
    Mystring s6("old text");
    s6=Mystring("new text");
    std::cout<<"moved s6:"<<s6<<endl;
    //clear function
    s1.clear();
    std::cout<<"after clear:"<<s1<<endl;
    return 0;
}