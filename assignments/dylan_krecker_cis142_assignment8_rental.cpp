// Dylan Krecker - ASSIGNMENT #8 - CIS 142 - 10/26/2026
// dylan_krecker_cis142_assignment8_rental.cpp
// A demonstration of inheritance and object oriented programming with an
// in-memory rental car database. All entries are based on the 'vehicle' class
// and then put inside a vector that accepts pointers to any object inheriting
// from 'vehicle'.
#include <iostream>
#include <string>
#include <vector>

using namespace std;
// The vehicle class has two constructors, a default one and one that takes in
// parameters for its data, alongside a destructor.
// It also contains various getters and setters for the inheritors to use.
class vehicle {
public:
	vehicle () : brand ("ford"), model ("f150"), base_rate (50.0) {}
	vehicle (string brand, string model, double base_rate)
			: brand (brand), model (model), base_rate (base_rate) {}
	virtual ~vehicle () = default;
	virtual double calculate_rental_cost (int);
	virtual string get_brand ();
	virtual string get_model ();
	virtual double get_base_rate ();
	virtual void set_model (string);
	virtual void set_brand (string) final;
	virtual void set_base_rate (double) final;
	virtual void display_info ();

private:
	string brand;
	string model;
	double base_rate;
};

// This function gets the rental cost for a "regular" vehicle
double
vehicle::calculate_rental_cost (int days) {
	return get_base_rate () * days;
}

// There are various getters.
// `vehicle::get_brand()` returns the brand name
string
vehicle::get_brand () {
	return brand;
}

// `vehicle::get_model()` returns the model name
string
vehicle::get_model () {
	return model;
}

// `vehicle::get_base_rate()` gets the base rate
double
vehicle::get_base_rate () {
	return base_rate;
}

// There are also setters

// `vehicle::set_brand()` sets the brand to a string
void
vehicle::set_brand (string b) {
	brand = b;
}

// `vehicle::set_model()` sets the model to a string
void
vehicle::set_model (string m) {
	model = m;
}

// `vehicle::set_base_rate()` sets the base rate of the vehicle
void
vehicle::set_base_rate (double b) {
	base_rate = b;
}

// There is also a function for displaying the information of a vehicle.
void
vehicle::display_info () {
	cout << get_brand () << " " << get_model ()
			 << ": IT COSTS: " << get_base_rate () << endl;
}

// The `car` class inherits from `vehicle`
// `calculate_rental_cost()` and `display_info()` functions are overriden in
// `vehicle`, while adding its own getter and setter for the AC
class car final : public vehicle {
public:
	car (string brand, string model, double base_rate, bool has_ac = false)
			: vehicle (brand, model, base_rate), has_ac (has_ac) {};
	bool get_has_ac ();
	void set_has_ac (bool);
	double calculate_rental_cost (int) override;
	void display_info () override;

private:
	bool has_ac;
};

// `car::get_has_ac()` is a `car`-specific getter for the AC data
bool
car::get_has_ac () {
	return has_ac;
}

// `car::set_has_ac()` is a `car`-specific setter for the AC data
void
car::set_has_ac (bool b) {
	has_ac = b;
}

// There is an override to up the rental cost by 10% if the car has AC
double
car::calculate_rental_cost (int days) {
	return get_base_rate () * days * (get_has_ac () ? 1.1 : 1);
}

// The diplay function warns the user about the increased rental cost
void
car::display_info () {
	cout << "IT IS A CAR CALLED THE " << get_brand () << " " << get_model ()
			 << " IT COSTS " << get_base_rate () << "!" << endl;
	if (get_has_ac ()) {
		cout << "BASE RATE INCREASED BY 10% BECAUSE AC IS USED!";
	} else {
		cout << "NO AC PRESENT" << endl;
	}
}

// The bike works similarly to the car class, except that there is helmet data
// instead of AC data. It also adds one getter and setter pair for this data.
class bike final : public vehicle {
public:
	bike (string brand, string model, double base_rate, bool has_helmet = false)
			: vehicle (brand, model, base_rate), has_helmet (has_helmet) {};
	bool get_has_helmet ();
	void set_has_helmet (bool);
	double calculate_rental_cost (int) override;
	void display_info () override;

private:
	bool has_helmet;
};

// `bike::get_has_helmet` gets if there is a helmet
bool
bike::get_has_helmet () {
	return has_helmet;
}

// `bike::set_has_helmet` is sets the "helmet" button on or off
void
bike::set_has_helmet (bool b) {
	has_helmet = b;
}

// This bike-specific function will add $5 per day rented if there is a helmet,
// and will otherwise add nothing
double
bike::calculate_rental_cost (int days) {
	return days * get_base_rate () + (get_has_helmet () ? 5 * days : 0);
}

// The display_info function works similarly as it does for other classes,
// except that it displays any possible helmet information
void
bike::display_info () {
	cout << "IT IS A BIKE CALLED THE " << get_brand () << " " << get_model ()
			 << " IT COSTS " << get_base_rate () << "!" << endl;
	if (get_has_helmet ()) {
		cout << "5 DOLLARS A DAY EXTRA BECAUSE A HELMET IS INCLUDED" << endl;
	} else {
		cout << "THERE IS NO HELMET PRESENT" << endl;
	}
}

int
main () {
	// The test program creates a vector of pointers to vehicle objects
	vector<vehicle *> t{ new vehicle{}, new car{ "toyota", "prius", 160.0, true },
		new bike{ "harley", "davidson", 20.0, false },
		new bike{ "big", "bike", 50.0, true } };
	// and edits one of its entries
	t[2]->set_base_rate (80.0);
	// now the program can iterate over the pointers, display the information and
	// cost over a week
	for (auto *v : t) {
		v->display_info ();
		cout << v->calculate_rental_cost (7) << " IS THE COST FOR 7 DAYS." << endl;
	}
	// Now the program will delete the pointers and vectors
	for (auto *v : t) {
		delete v;
	}
	t.clear ();
}
