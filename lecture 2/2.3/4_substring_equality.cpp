#include <iostream>
#include <cmath>
#include <ctime>
#include <string>
#include <vector>

using namespace std;

class Solver {
	string s;
	vector<unsigned long long int> H1;//[s.size()];
	vector<unsigned long long int> H2;//[s.size()];
	const unsigned long long int prime_1 = pow(10,9) + 7;
	const unsigned long long int prime_2 = pow(10,9) + 9;
	const unsigned long long int mutiplier = 263;
public:	

	Solver(string s) : s(s) {
		//long int m1 = rand() % prime;
		//long int m2 = rand() % prime;
		H1.resize(s.size());
		H2.resize(s.size());
		//int hash_temp = 0;
		/*H1[s.size()-1] = 0;
		H2[s.size()-1] = 0;
		for(int i=s.size()-2;i>=0;i--)
		{
			H1[i] = (H1[i+1] * mutiplier + s[i]) % prime_1;
			H2[i] = (H2[i+1] * mutiplier + s[i]) % prime_2;
			//H1[i] = (H1[i+1] + s[i] - s[i];
		}*/
		H1[0] = s[0];
		H2[0] = s[0];
		for(int i=1;i<s.size();i++)
		{
			H1[i] = (H1[i-1] * mutiplier + s[i]) % prime_1;
			H2[i] = (H2[i-1] * mutiplier + s[i]) % prime_2;
			cout<<"H1["<<i<<"]: "<<H1[i]<<"  H2["<<i<<"]:"<<H2[i]<<endl;
		}
		// initialization, precalculation
	}
	
	void calculate(int a,int b, int l)
	{
		cout<<"\n\n";
		if(static_cast<int>(H1[a+l] - pow(mutiplier, l) * H1[a]) % prime_1 == static_cast<int>(H1[b+l] - pow(mutiplier, l) * H1[b]) % prime_1)
		{
			//cout<<static_cast<int>(H1[a+l-1] - pow(mutiplier, l) * H1[a]) % prime_1<<"  "<<static_cast<int>(H1[b+l-1] - pow(mutiplier, l) * H1[b]) % prime_1<<endl;
			if(static_cast<int>(H2[a+l-1] - pow(mutiplier, l) * H2[a]) % prime_2 == static_cast<int>(H2[b+l-1] - pow(mutiplier, l) * H2[b]) % prime_2)
			{
				//cout<<static_cast<int>(H2[a+l-1] - pow(mutiplier, l) * H2[a]) % prime_2<<"  "<<static_cast<int>(H2[b+l-1] - pow(mutiplier, l) * H2[b]) % prime_2<<endl;
				cout<<"yes"<<endl;
				return;
			}
		}
		
		cout<<"no"<<endl;
	}
	
};

int main() {
	ios_base::sync_with_stdio(0), cin.tie(0);

	string s;
	int q;
	cin >> s >> q;
	Solver solver(s);
	for (int i = 0; i < q; i++) {
		int a, b, l;
		cin >> a >> b >> l;
		//cout << (solver.ask(a, b, l) ? "Yes\n" : "No\n");
		solver.calculate(a,b,l);
	}
}
