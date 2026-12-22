import math

width, height = 40, 20
angle = 0.5  # Rotation in radians

# Original triangle corners in [-5, 5] space
ax, ay =  0,  3
bx, by =  3, -2
cx, cy = -3, -2

# 1. Rotate corners
rax = ax * math.cos(angle) - ay * math.sin(angle)
ray = ax * math.sin(angle) + ay * math.cos(angle)
rbx = bx * math.cos(angle) - by * math.sin(angle)
rby = bx * math.sin(angle) + by * math.cos(angle)
rcx = cx * math.cos(angle) - cy * math.sin(angle)
rcy = cx * math.sin(angle) + cy * math.cos(angle)

# 2. Draw grid
for row in range(height):
    for col in range(width):
        # Convert canvas (col, row) to [-5, 5]
        x = ((2.0 * col) / width - 1.0) * 5.0
        y = (1.0 - (2.0 * row) / height) * 5.0

        # Check which side of each edge (x, y) is on
        e1 = (x - rax) * (rby - ray) - (y - ray) * (rbx - rax)
        e2 = (x - rbx) * (rcy - rby) - (y - rby) * (rcx - rbx)
        e3 = (x - rcx) * (ray - rcy) - (y - rcy) * (rax - rcx)

        # Inside triangle if all 3 checks share the same sign
        if (e1 >= 0 and e2 >= 0 and e3 >= 0) or (e1 <= 0 and e2 <= 0 and e3 <= 0):
            if abs(e1) < 1.978 or abs(e2) < 1.978 or abs(e3) < 1.978:
                print("*", end="")  # '*' outline
            else:
                print("#", end="")  # '#' fill
        else:
            print(" ", end="")
    print()
