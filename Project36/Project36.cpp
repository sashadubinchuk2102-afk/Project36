#include <iostream>
#include <string>
using namespace std;

size_t strLen(const char* str)
{
	size_t counter = 0;
	while (str[counter] != '\0')
		counter++;
	return counter;
}

void strCopy(char*& dest, const char* source)
{
	size_t size = strLen(source) + 1;
	for (size_t i = 0; i < size; i++)
		dest[i] = source[i];
}

class Contact
{
private:
	char* name = nullptr;
	char* info = nullptr;
	string homePhone = "none";
	string workPhone = "none";
	string mobilePhone = "none";

	void CopyStrField(char*& dest, const char* source)
	{
		if (dest != nullptr)
			delete[] dest;

		size_t size = strLen(source) + 1;
		dest = new char[size];
		strCopy(dest, source);
	}

	bool isValidStr(const char* str)
	{
		return !(str == nullptr || str[0] == '\0');
	}

public:
	Contact() = default;

	Contact(const char* name)
		: Contact(name, "none", "none", "none", "no info")
	{
		cout << "Ctor with 1 parameter" << endl;
	}

	Contact(const char* name, const char* info)
		: Contact(name, "none", "none", "none", info)
	{
		cout << "Ctor with 2 parameters" << endl;
	}

	Contact(const char* name,
		const string& home,
		const string& work,
		const string& mobile,
		const char* info)
		: homePhone{ home }, workPhone{ work }, mobilePhone{ mobile }
	{
		cout << "Ctor with 5 parameters" << endl;
		setName(name);
		setInfo(info);
	}

	~Contact()
	{
		cout << "Dtor for " << (name ? name : "Unknown") << endl;
		if (name != nullptr)
			delete[] name;
		if (info != nullptr)
			delete[] info;
	}

	void setName(const char* name)
	{
		if (isValidStr(name))
			CopyStrField(this->name, name);
	}

	void setInfo(const char* info)
	{
		if (isValidStr(info))
			CopyStrField(this->info, info);
	}

	void setPhones(const string& home, const string& work, const string& mobile)
	{
		this->homePhone = home;
		this->workPhone = work;
		this->mobilePhone = mobile;
	}

	const char* getName() const
	{
		return this->name;
	}

	const char* getInfo() const
	{
		return this->info;
	}

	void print() const
	{
		cout << "\n======= CONTACT INFO =======" << endl;
		cout << "Name       :: " << (name ? name : "no name") << endl;
		cout << "Home phone :: " << homePhone << endl;
		cout << "Work phone :: " << workPhone << endl;
		cout << "Mobile     :: " << mobilePhone << endl;
		cout << "Info       :: " << (info ? info : "no info") << endl;
	}

	void input()
	{
		char buffer[100];

		cout << "Enter full name   :: ";
		cin.ignore();
		cin.getline(buffer, 100);
		setName(buffer);

		cout << "Enter home phone  :: ";
		getline(cin, homePhone);

		cout << "Enter work phone  :: ";
		getline(cin, workPhone);

		cout << "Enter mobile phone:: ";
		getline(cin, mobilePhone);

		cout << "Enter info        :: ";
		cin.getline(buffer, 100);
		setInfo(buffer);
	}
};


int main()
{
	cout << "Creating contact with 1 param" << endl;
	Contact c1("John Smith");
	c1.print();

	cout << endl;
	cin.get();

	cout << "Creating contact with 2 params" << endl;
	Contact c2("Alice", "Friend from school");
	c2.print();

	cout << endl;
	cin.get();

	cout << "Creating contact with 5 params" << endl;
	Contact c3("Bob Brown", "123-45-67", "543-21-09", "+380991234567", "Work colleague");
	c3.print();

	cout << endl;
	cin.get();

	cout << "Enter new contact manually" << endl;
	Contact userContact;
	userContact.input();
	userContact.print();

	cout << endl;
	cin.get();

	cout << "Program end" << endl;
}

