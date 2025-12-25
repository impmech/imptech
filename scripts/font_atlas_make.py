from PIL import Image, ImageDraw, ImageFont

font_file = "assets/NotoSansMono-Regular.ttf"
font_size = 18 

box_width = 12 
box_height = 24 

row_length = 32
sheet_width = box_width * row_length 
sheet_height = 256 

atlas = Image.new('RGBA', (sheet_width, sheet_height), color = (0, 0, 0, 0))
draw = ImageDraw.Draw(atlas)

font = ImageFont.truetype(font_file, font_size)

x = 0 
y = 0 

for i in range(256):
    char = chr(i)
    draw.text((x, y), char, fill=(255, 255, 255), font=font)

    x += box_width
    if x >= sheet_width:
        x = 0 
        y += box_height

atlas.save("font_atlas.png")
