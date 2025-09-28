#ifndef MONEY
#define MONEY

class Money {
	private:
		int value;
		
	public:
		Money();
		Money(int pValue): value(pValue) {}
		~Money();

		int getValue();

};

#endif
