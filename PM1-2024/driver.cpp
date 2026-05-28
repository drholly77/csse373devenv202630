#include "Wrapper.h"
#include "CharacterCArray.h"
#include "TextSet.h"
#include "UnlabeledUndirectedGraph.h"
#pragma warning( disable :4244 )

void loadDictionary(Text& dictionaryFilename, TextSet& words, Integer searchWordLength)
{
	Text word;
	File inputF;
	Boolean successful;

	inputF.openFile(dictionaryFilename, File::openForRead, successful);
	if (successful) {
		Integer filesize;
		words.clear();
		inputF.read(filesize, successful);
		for (int k = 0; k < filesize; k++) {
			inputF.read(word, successful);
			if (word.size() == searchWordLength) {
				words.add(word);
			} // end if
		} // end for
		inputF.closeFile(successful);
	}
	else {
		wcout << "Error reading dictionary data file " << dictionaryFilename << endl;
		wcout << "Colocate << dictionaryFilename << and this executable in the same folder" << endl << endl;
	} // end if
}

//-------------------------------------------------------------------

void loadPuzzle(Text& puzzleFilename, Text& puzzleWord, UnlabeledUndirectedGraph& g)
{

	File inputF;
	Boolean successful;
	Integer numberOfVerticies, numberOfEdges;

	inputF.openFile(puzzleFilename, File::openForRead, successful);
	inputF.read(puzzleWord, successful);
	numberOfVerticies = puzzleWord.size();
	inputF.read(numberOfEdges, successful);

	if (successful) {
		g.clear();
		g.setNumberOfVertices(numberOfVerticies);
		for (int k = 0; k < numberOfEdges; k++) {
			Integer v1, v2;
			inputF.read(v1, successful);
			inputF.read(v2, successful);
			g.addEdge(v1, v2);
		}
		inputF.closeFile(successful);
	}
	else {
		wcout << "Error opening data file: " << puzzleFilename << endl;
	} // end if
}

//-------------------------------------------------------------------

void initializeVertexLabelMap(Text& puzzleWord, VertexLabelMap& labelMap) 
//! restores puzzleWord
//! replaces labelMap
//! requires |puzzleWord| >= 1
//! ensures labelMap.lowerBound = 1 and labelMap.upperBound = |puzzleWord| and
//!         for all k:integer (0 <= k < |puzzleWord|) -> labelMap(k+1) = destring(puzzleWord[k,k+1)) 
{
	Integer numberOfVertices = puzzleWord.size();
	labelMap.setBounds(1, numberOfVertices);

	for (int k = 0, j = (k + 1); k < numberOfVertices; k++, j++) {
		labelMap[j] = puzzleWord[k];
	}
}

//-------------------------------------------------------------------
// main executable body
//-------------------------------------------------------------------

int main(int argc, char* argv[])
//! restores argc, argv
//! requires argv[1] to be filename for data dictionary and
//!          argv[2] to be filename for graph data
//!          argv[3] to be the target length of word to search for 
//! ensures performs dfs of graph for words of target length and output list of words found
{
	Text dictionaryFile = argv[1];
	Text puzzleDataFile = argv[2];
	Integer searchWordLength = atoi(argv[3]);

	TextSet dictionary;
	VertexLabelMap labelMap;
	Text puzzleWord;
	UnlabeledUndirectedGraph g1;
	Integer lowerBound, numberOfVerticies;

	const int numberCommandLineParameter = 4;
	if (argc != numberCommandLineParameter) {
		wcout << "Error: incorrect number of command line parameters passed to operation main" << endl;
		return 1;
	}

	//----------------------------------------------------------------------------------------------------
	// load data
	// ToDo: nothing. This has been done for you
	//----------------------------------------------------------------------------------------------------
	loadDictionary(dictionaryFile, dictionary, searchWordLength);
	loadPuzzle(puzzleDataFile, puzzleWord, g1);
	initializeVertexLabelMap(puzzleWord, labelMap);
	// Note: 
	// Uncomment any of the following 3 lines in order to send to the output
	// console the data that has just been loaded
	// 
	//wcout << "|dictionary| :" << dictionary.size() << endl;
	//wcout << "g1: " << g1 << endl;
	//wcout << "labelMap: " << labelMap << endl;
	labelMap.getBounds(lowerBound, numberOfVerticies);

	//----------------------------------------------------------------------------------------------------
	// Find words of length 'searchWordLength'
	// Note: Add calls to your operation(s) in this section
	//----------------------------------------------------------------------------------------------------

	// ToDo: (1) Write a recursive DFS to find solution words and build a solution collection

	//----------------------------------------------------------------------------------------------------
	// Use the loop below to output the solution words found by DFS
	// ToDo: (2) set 'z' in 'for' loop (below) to the size of your solution collection
	// Required: the only output from your app must be your collection of words
	//           one per line. This is for grading purposes
	//----------------------------------------------------------------------------------------------------
	for (int k = 0, z = 0; k < z; k++) {
		Text word;
		// ToDo: (3) Obtain and display each word from your solution collection

		wcout << word << endl;
	}

	return 0;
}	// end main