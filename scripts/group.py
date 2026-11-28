# Written by Patrick H.

class Point:
    i = 0
    j = 0
    k = 0
    def __init__(self, i, j, k):
        self.i = i
        self.j = j
        self.k = k

    def translate(self, iShift, jShift, kShift):
        self.i += iShift
        self.j += jShift
        self.k += kShift

    def componentSum(self):
        return self.i + self.j + self.k

    def asString(self):
        return "(" + str(self.i) + ", " + str(self.j) + ", " + str(self.k) + ")";


generatorRegions = {
        'B' : 's',
        'C' : 't',
        'A' : 'u'
}

def resetGeneratorRegions():
    generatorRegions['B'] = 's'
    generatorRegions['C'] = 't'
    generatorRegions['A'] = 'u'

def wordToPoint(word):
    resetGeneratorRegions()
    start = Point(0, -1, 0)
    for i in word:
        if i == generatorRegions['A']:
            if start.componentSum() > 0:
                start.translate(0, -1, -1)
            else:
                start.translate(0, 1, 1)
            generatorRegions['B'], generatorRegions['C'] = generatorRegions['C'], generatorRegions['B']
        elif i == generatorRegions['B']:
            if start.componentSum() > 0:
                start.translate(-1, 0, -1)
            else:
                start.translate(1, 0, 1)
            generatorRegions['A'], generatorRegions['C'] = generatorRegions['C'], generatorRegions['A']
        elif i == generatorRegions['C']:
            if start.componentSum() > 0:
                start.translate(-1, -1, 0)
            else:
                start.translate(1, 1, 0)
            generatorRegions['A'], generatorRegions['B'] = generatorRegions['B'], generatorRegions['A']

    return start
