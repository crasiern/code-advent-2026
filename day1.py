id_dict = {}

def id_counter(id):
    new_value = 1
    if id in id_dict:
        new_value = id_dict.get(id) + 1
    id_dict.update({id: new_value})
    return

with open("day1input.txt", "r") as f:
    id_codes = f.readlines()

for id_code in id_codes:
    id_counter(id_code.strip())

dict_iter = iter(dict(sorted(id_dict.items(), key=lambda c : c[1], reverse=False)))
product = 1
for _ in range(3):
    product *= int(next(dict_iter))

print(f'The Product of the Least 3 Common Items is: {product}')















