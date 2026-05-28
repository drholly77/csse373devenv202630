//-------------------------------------------------------------------
// file: driver.cpp
//-------------------------------------------------------------------

//-------------------------------------------------------------------
// obtain classes and operations from Include files
//-------------------------------------------------------------------

#include "wrapper.h"
#include "TextSeq.h"


//-------------------------------------------------------------------
// program operations
//-------------------------------------------------------------------

void displayMenu (void)
{
	wcout << endl;
	wcout << "---------------------------------------------" << endl;
	wcout << endl;
	wcout << "     Command -  Result" << endl;
	wcout << "        g - toggle display menu" << endl;
	wcout << "        e - add" << endl;
	wcout << "        d - remove" << endl;
	wcout << "        r - replace entry" << endl;
	wcout << "        f - access entry" << endl;
	wcout << "        x - transfer from" << endl;
	wcout << "        a - append" << endl;
	wcout << "        s - split" << endl;
	wcout << "        z - length" << endl;
	wcout << "        = - copy" << endl;
	wcout << "        p - display" << endl;
	wcout << "        c - clear" << endl;
	wcout << "        q - quit program" << endl;
	wcout << endl;
	wcout << "---------------------------------------------" << endl;
	wcout << endl << "        command:";
}	// showMenu

//-------------------------------------------------------------------

void getCommand (Character& command)
{
	wcin >> command;
	wcout << endl;
}	// getCommand

//-------------------------------------------------------------------

Integer getIndex (ArrayOfSequences& aS)
{
	Integer index, lb, ub;

	aS.getBounds(lb, ub);
	do {
		wcout << "which Sequence? " << lb << ".." << ub << ":";
		wcin >> index;
	} while ((index < lb) || (index > ub));
	wcout << endl;
	return (index);
}	// getIndex

//-------------------------------------------------------------------

Integer getPosition (Integer maxAllowable)
{
	Integer position;

	do {
		wcout << "which position? 0.." << maxAllowable << ":";

		wcin >> position;
		wcout << endl;
	} while ((position < 0) || (position > maxAllowable));
	return (position);
}	// getPosition

//-------------------------------------------------------------------

void getText (Text& s)
{
	wcout << "Enter text string:";
	wcin >> s;
}	// getText

//-------------------------------------------------------------------

void doAdd(ArrayOfSequences& aS)   // Note: the '&' after the type name means 'pass by reference' in C++
{
	Integer i, p;
	Text x;

	wcout << "Add to ";
	i = getIndex(aS);
	wcout << "At ";
	p = getPosition(aS[i].length());
	getText(x);
	aS[i].add(p, x);

	wcout << endl << "s" << i << ".add(" << p << ", x); executed." << endl;
	wcout << "x = " << x << endl;
} // doAdd

//-------------------------------------------------------------------

void doRemove (ArrayOfSequences& aS)
{
	Integer i, p, size;
	Text x;

	wcout << "Remove from ";
	i = getIndex(aS);
	size = aS[i].length();
	if (size > 0) {
		wcout << "At ";
		p = getPosition(size - 1);
		aS[i].remove(p, x);
		wcout << endl << "s" << i << ".remove(" << p << ", x); executed." << endl;
		wcout << "x = " << x << endl;
	} else {
		wcout << "Error: |s" << i << "| = 0 - cannot remove from an empty sequence." << endl;
	} // end if
}	// doRemove

//-------------------------------------------------------------------

void doReplaceEntry (ArrayOfSequences& aS)
{
	Integer i, p, size;
	Text x;

	wcout << "Replace entry in ";
	i = getIndex(aS);
	size = aS[i].length();
	if (size > 0) {
		wcout << "At ";
		p = getPosition(size - 1);
		getText(x);
		aS[i].replaceEntry(p, x);
		wcout << endl << "s" << i << ".replaceEntry(" << p << ", x); executed." << endl;
		wcout << "x = " << x << endl;
	} else {
		wcout << "Error: |s" << i << "| = 0 - cannot replace an entry in an empty sequence." << endl;
	} // end if
}	// doReplaceEntry

//-------------------------------------------------------------------

void doAppend (ArrayOfSequences& aS)
{
	Integer i1, i2;

	do {
		wcout << "Append from ";
		i1 = getIndex(aS);
		wcout << "To ";
		i2 = getIndex(aS);
		if (i1 == i2) {
			wcout << "Error: Cannot append a sequence to itself." << endl;
		}
	} while (i1 == i2);
	aS[i2].append(aS[i1]);
	wcout << "s" << i2 << ".append(s" << i1 << "); executed." << endl;
}	// doAppend

//-------------------------------------------------------------------

void doSplit (ArrayOfSequences& aS)
{
	Integer i1, i2, p;

	do {
		wcout << "Split from ";
		i1 = getIndex(aS);
		wcout << "To ";
		i2 = getIndex(aS);
		if (i1 == i2) {
			wcout << "Error: Cannot split a sequence to itself." << endl;
		}
	} while (i1 == i2);

	wcout << "At ";
	p = getPosition(aS[i1].length());
	aS[i1].split(p, aS[i2]);
	wcout << "s" << i1 <<".split(" << p << ", s" << i2 << "); executed." << endl;
}	// doSplit

//-------------------------------------------------------------------

void doEntry (ArrayOfSequences& aS)
{
	Integer i, p, size;

	wcout << "Access entry in ";
	i = getIndex(aS);
	size = aS[i].length();
	if (size > 0) {
		wcout << "At ";
		p = getPosition(size - 1);
		wcout << "s" << i << ".entry(" << p << ") = " << aS[i].entry(p) << endl;
	}
	else {
		wcout << "Error: |s" << i << "| = 0 - cannot access an empty sequence." << endl;
	} // end if
}	// doEntry

//-------------------------------------------------------------------

void doLength (ArrayOfSequences& aS)
{
	Integer i, z;

	wcout << "Length of ";
	i = getIndex(aS);
	wcout << "|s" << i << "| = " << aS[i].length() << endl;
}	// doLength

//-------------------------------------------------------------------

void doClear (ArrayOfSequences& aS)
{
	Integer i;

	wcout << "Clear ";
	i = getIndex(aS);
	aS[i].clear();
	wcout << "s" << i << ".clear(); executed." << endl;
}	// doClear

//-------------------------------------------------------------------

void doTransferFrom (ArrayOfSequences& aS)
{
	Integer i1, i2, p;

	do {
		wcout << "Transfer from ";
		i1 = getIndex(aS);
		wcout << "To ";
		i2 = getIndex(aS);
		if (i1 == i2) {
			wcout << "Error: Cannot transferFrom a sequence to itself." << endl;
		}
	} while (i1 == i2);
	aS[i2].transferFrom(aS[i1]);
	wcout << endl << "s" << i2 << ".transferFrom(s" << i1 << "); executed." << endl;
}	// doTransferFrom

//-------------------------------------------------------------------

void doCopy (ArrayOfSequences& aS)
{
	Integer i1, i2, p;

	do {
		wcout << "Copy from ";
		i1 = getIndex(aS);
		wcout << "To ";
		i2 = getIndex(aS);
		if (i1 == i2) {
			wcout << "Error: Cannot copy a sequence to itself." << endl;
		}
	} while (i1 == i2);
	aS[i2] = aS[i1];
	wcout << endl << "s" << i2 << " = s" << i1 << "; executed." << endl;
}	// doCopy

//-------------------------------------------------------------------


void doDisplay (ArrayOfSequences& aS)
{
	Integer i;

	wcout << "Display ";
	i = getIndex(aS);
	wcout << "s" << i << " = ";
	wcout << aS[i] << endl;
}	// doDisplay

//-------------------------------------------------------------------

void dispatchCommand (
		Character command,
		Boolean& showMenu,
		ArrayOfSequences& aS
	)
{
	switch (command) {
		case 'g':	// toggle display Menu
			showMenu = !showMenu;
			break;
		case 'e':
			doAdd(aS);
			break;
	
		case 'd':
			doRemove(aS);
			break;

		case 'r':
			doReplaceEntry(aS);
			break;
		case 'a':
			doAppend(aS);
			break;
		case 's':
			doSplit(aS);
			break;
		case 'f':
			doEntry(aS);
			break;
		case 'z':
			doLength(aS);
			break;
		case 'x':
			doTransferFrom(aS);
			break;
		case '=':
			doCopy(aS);
			break;
		case 'c':
			doClear(aS);
			break;

		case 'p':
			doDisplay(aS);
			break;	
		case 'q':
			wcout << "Quit Command Interpreter" << endl;
			break;
		default:
			wcout << "Unknown command: " << command << endl;
			wcout << "Please reenter your command" << endl;
			break;
	}	// end switch
}	// dispatchCommand

//-------------------------------------------------------------------

void commandController (
		ArrayOfSequences& aS1,
		Boolean& showMenu
	)
{
	Character command;

	do {
		if (showMenu) {
			displayMenu();
		}	// end if
		getCommand(command);
		dispatchCommand(command, showMenu, aS1);
	} while (command != 'q' && command != 'Q');
} // commandController

//-------------------------------------------------------------------
// main executable body
//-------------------------------------------------------------------

int main (int argc, char* argv[])
{
	Boolean showMenu = (argc == 1);
	ArrayOfSequences aS1;

	commandController(aS1, showMenu);
	wcout << "end program" << endl;
	return 0;
}	// end main
