#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

static double sens_round(double S)
{
	return round(S * 1000.0) / 1000.0;
}

static void print_header(vector<int>& input_history, int iter_counter)
{
	system("cls");
	cout <<
		"====================================="
		"\n  HOBOJLOL'S SENSITIVITY CALCULATOR  "
		"\n=====================================\n";
	if (iter_counter > 0)
	{
		cout
			<< "\n Input History: \n";
		for (int i = 0; i < iter_counter; i++)
		{
			cout << input_history[i];
			if (i < iter_counter - 1) cout << ",";
		}
	}
	else cout << "\n\n";
}

int main()
{
	cout << fixed << setprecision(3);

	const double min_sensitivity = 0.01;  // valorant minimum sens
	const double start_eDPI = 280.0; // TenZ said 280 is best
	const double initial_range = 0.5; // 50% range from start edpi
	const double deviation_scale = 0.125; // mimics PSA method scaling

	vector<double> low_history;
	vector<double> mid_history;
	vector<double> high_history;
	vector<int> input_history;
	int iter_counter = 0;

	int DPI;
	while (true)
	{
		print_header(input_history, iter_counter);
		cout << "\nEnter your mouse DPI: " << flush;
		if (cin >> DPI) break;
		else
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}

	double mid = start_eDPI / DPI;
	double low = mid * initial_range;
	double high = mid * (1.0 + initial_range);

	bool begin_refining = false;
	while (true)
	{
		double high_rounded = sens_round(high);
		double low_rounded = sens_round(low);
		if (high_rounded == low_rounded) break;

		low_history.push_back(low);
		mid_history.push_back(mid);
		high_history.push_back(high);
		double deviation = (high - low) * deviation_scale;

		while (true)
		{
			print_header(input_history, iter_counter);
			cout
				<< "\n------------ ITERATION " << iter_counter + 1 << " ------------"
				<< "\n  1. Low:  " << low_rounded
				<< "\n  2. High: " << high_rounded
				<< "\n Which sensitivity feels the most"
				<< "\n comfortable? ('1' or '2'): " << endl;
			int choice;
			cin >> choice;
			switch (choice)
			{
			case 1:
				high = mid + deviation;
				mid = (mid + low) * 0.5; // average
				low -= deviation;
				if (high < min_sensitivity)
				{
					high = min_sensitivity;
				}
				if (low < min_sensitivity)
				{
					low = min_sensitivity;
					mid = (low + high) * 0.5; // average
				}
				begin_refining = true;
				iter_counter++;
				input_history.push_back(choice);
				break;

			case 2:
				if (begin_refining)
				{
					low = mid - deviation;
					mid = (mid + high) * 0.5; // average
					high += deviation;
				}
				else
				{
					low = mid;
					mid = high;
					high += mid - low;
				}
				iter_counter++;
				input_history.push_back(choice);
				break;

			default:
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				continue;
			}
			break;
		}
	}

	print_header(input_history, iter_counter);
	cout
		<< "\n-------------- RESULTS --------------"
		<< "\n FINAL SENSITIVITY:    " << sens_round(mid)
		<< "\n DPI:                  " << setprecision(0) << DPI
		<< "\n eDPI (DPI × Sens):    " << mid * DPI
		<< "\n Iterations:           " << iter_counter
		<< "\n=====================================\n"
		<< "\nPress enter to exit." << endl;

	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
	return 0;
}
