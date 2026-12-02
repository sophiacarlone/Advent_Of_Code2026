#Scanner for python
import operator

map = {}
values = []

f = open("file.txt", 'r')
for line in f:
    line = line.replace("\n", "")
    print(line)

    val = map.get(line,-1)
    if(val != -1):
        val += 1
    else:
        val = 0
    
    map.update({line:val})

f.close()

values = map.values()
print(map)

pairs = map.items()
sorted_map = dict(sorted(pairs, key=lambda pairs : pairs[1], reverse=True))
print(sorted_map)

a = int(sorted_map.popitem()[0])
b = int(sorted_map.popitem()[0])
c = int(sorted_map.popitem()[0])

print(str(a * b * c))

