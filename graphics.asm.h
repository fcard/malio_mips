#ifndef GRAPHICS_H
#define GRAPHICS_H

#define SCREEN_SIZE_BYTES 65536
#define SCREEN_SIZE_WORDS 262144
#define SCREEN_SIZE_WORDS_2x 524288
#define SCREEN_SIZE_WORDS_3x 786432

.data
graphics.layer.which:
  .space SCREEN_SIZE_BYTES

graphics.layer.1:
  .space SCREEN_SIZE_WORDS

graphics.layer.2:
  .space SCREEN_SIZE_WORDS

graphics.layer.3:
  .space SCREEN_SIZE_WORDS

graphics.layer.4:
  .space SCREEN_SIZE_WORDS

#include "include_sprites.asm.h"

.text
.macro graphics.load_image.impl($image, $which_layer, $x, $y, $layers, $layers.which, $palette, $width, $height, $index, $aux)
  andi $aux, $image, 1
  andi $image, $image, 0xfffffffe
  bne $aux, $zero, inverted

  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  sll $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  sll $x, $x, 2
  sll $aux, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  addi $image, $image, 40
  move $index, $zero

loop:
  lbu $aux, 0($image)
  beq $aux, $zero, loop.next
  sll $aux, $aux, 2
  add $aux, $aux, $palette
  lw $aux, -4($aux)
  sw $aux, 0($layers)
  lbu $aux, 0($layers.which)
  bge $aux, $which_layer, loop.next
  sb $which_layer, 0($layers.which)
  
loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, 1
  bne $index, $width, loop
  sll $aux, $width, 2
  sub $layers, $layers, $aux
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  move $index, $zero
  addi $height, $height, -1
  bne $height, $zero, loop
  j end

inverted:
  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  sll $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  sll $x, $x, 2
  sll $aux, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  addi $image, $image, 40
  add $image, $image, $width
  addi $image, $image, -1
  move $index, $zero

inverted.loop:
  lbu $aux, 0($image)
  beq $aux, $zero, inverted.loop.next
  sll $aux, $aux, 2
  add $aux, $aux, $palette
  lw $aux, -4($aux)
  sw $aux, 0($layers)
  lbu $aux, 0($layers.which)
  bge $aux, $which_layer, inverted.loop.next
  sb $which_layer, 0($layers.which)
  
inverted.loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, -1
  bne $index, $width, inverted.loop
  sll $aux, $width, 2
  sub $layers, $layers, $aux
  sub $layers.which, $layers.which, $width
  add $image, $image, $width
  add $image, $image, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  move $index, $zero
  addi $height, $height, -1
  bne $height, $zero, inverted.loop

end:
.end_macro

.macro graphics.load_image_downup.impl($image, $which_layer, $x, $y, $layers, $layers.which, $palette, $width, $height, $index, $aux)
  andi $aux, $image, 1
  andi $image, $image, 0xfffffffe
  bne $aux, $zero, inverted

  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  sll $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  sll $x, $x, 2
  sll $aux, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  addi $image, $image, 40
  mul $aux, $width, $height
  add $image, $image, $aux
  sub $image, $image, $width
  move $index, $zero

loop:
  lbu $aux, 0($image)
  beq $aux, $zero, loop.next
  sll $aux, $aux, 2
  add $aux, $aux, $palette
  lw $aux, -4($aux)
  sw $aux, 0($layers)
  lbu $aux, 0($layers.which)
  bge $aux, $which_layer, loop.next
  sb $which_layer, 0($layers.which)
  
loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, 1
  bne $index, $width, loop
  sll $aux, $width, 2
  sub $layers, $layers, $aux
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  move $index, $zero
  addi $height, $height, -1
  sub $image, $image, $width
  sub $image, $image, $width
  bne $height, $zero, loop
  j end

inverted:
  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  sll $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  sll $x, $x, 2
  sll $aux, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  addi $image, $image, 40
  mul $aux, $width, $height
  add $image, $image, $aux
  addi $image, $image, -1
  move $index, $zero

inverted.loop:
  lbu $aux, 0($image)
  beq $aux, $zero, inverted.loop.next
  sll $aux, $aux, 2
  add $aux, $aux, $palette
  lw $aux, -4($aux)
  sw $aux, 0($layers)
  lbu $aux, 0($layers.which)
  bge $aux, $which_layer, inverted.loop.next
  sb $which_layer, 0($layers.which)
  
inverted.loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, -1
  bne $index, $width, inverted.loop
  sll $aux, $width, 2
  sub $layers, $layers, $aux
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  move $index, $zero
  addi $height, $height, -1
  bne $height, $zero, inverted.loop

end:
.end_macro

.macro graphics.load_image_partial.impl($image, $which_layer, $x, $y, $h, $w, $layers, $layers.which, $palette, $width, $height, $index, $aux)
  beq $h, $zero, end
  andi $aux, $image, 1
  andi $image, $image, 0xfffffffe
  bne $aux, $zero, inverted

  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  sll $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  sll $x, $x, 2
  sll $aux, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  addi $image, $image, 40
  move $index, $zero

loop:
  lbu $aux, 0($image)
  beq $aux, $zero, loop.next
  sll $aux, $aux, 2
  add $aux, $aux, $palette
  lw $aux, -4($aux)
  sw $aux, 0($layers)
  lbu $aux, 0($layers.which)
  bge $aux, $which_layer, loop.next
  sb $which_layer, 0($layers.which)
  
loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, 1
  bne $index, $w, loop
  sll $aux, $width, 2
  sub $layers, $layers, $aux
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  move $index, $zero
  addi $h, $h, -1
  bne $h, $zero, loop
  j end

inverted:
  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  sll $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  sll $x, $x, 2
  sll $aux, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux
  lw $height, 0($image)
  lw $width,  4($image)
  addi $palette, $image, 8
  addi $image, $image, 40
  add $image, $image, $width
  addi $image, $image, -1
  move $index, $zero

inverted.loop:
  lbu $aux, 0($image)
  beq $aux, $zero, inverted.loop.next
  sll $aux, $aux, 2
  add $aux, $aux, $palette
  lw $aux, -4($aux)
  sw $aux, 0($layers)
  lbu $aux, 0($layers.which)
  bge $aux, $which_layer, inverted.loop.next
  sb $which_layer, 0($layers.which)
  
inverted.loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  addi $image, $image, -1
  bne $index, $w, inverted.loop
  sll $aux, $width, 2
  sub $layers, $layers, $aux
  sub $layers.which, $layers.which, $width
  add $image, $image, $width
  add $image, $image, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  move $index, $zero
  addi $h, $h, -1
  bne $h, $zero, inverted.loop

end:
.end_macro

.macro graphics.clear_image.impl($image, $which_layer, $x, $y, $layers, $layers.which, $width, $height, $index, $aux)
  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  sll $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  sll $x, $x, 2
  sll $aux, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux
  lw $height, 0($image)
  lw $width,  4($image)
  move $index, $zero

loop:
  sw $zero, 0($layers)
  lbu $aux, 0($layers.which)
  bne $aux, $which_layer, loop.next
  move $aux, $which_layer
  beq $aux, $zero, loop.next
  beq $aux, 1, loop.layer2
  beq $aux, 2, loop.layer3
loop.layer4:
  lw $aux, -SCREEN_SIZE_WORDS($layers)
  andi $aux, $aux, 0xff000000
  beq $aux, $zero, loop.layer4.b
  li $aux, 2
  sb $aux, 0($layers.which)
  j loop.next
loop.layer4.b:
  lw $aux, -SCREEN_SIZE_WORDS_2x($layers)
  andi $aux, $aux, 0xff000000
  beq $aux, $zero, loop.layer4.c
  li $aux, 1
  sb $aux, 0($layers.which)
  j loop.next
loop.layer4.c:
  sb $zero, 0($layers.which)
  j loop.next
  
loop.layer3:
  lw $aux, -SCREEN_SIZE_WORDS($layers)
  andi $aux, $aux, 0xff000000
  beq $aux, $zero, loop.layer3.b
  li $aux, 1
  sb $aux, 0($layers.which)
  j loop.next
loop.layer3.b:
  sb $zero, 0($layers.which)
  j loop.next
  
loop.layer2:
  sb $zero, 0($layers.which)
  
loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  bne $index, $width, loop
  sll $aux, $width, 2
  sub $layers, $layers, $aux
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  move $index, $zero
  addi $height, $height, -1
  bne $height, $zero, loop
.end_macro

.macro graphics.clear_image_partial.impl($image, $which_layer, $x, $y, $h, $w, $layers, $layers.which, $width, $height, $index, $aux)
  beq $h, $zero, end
  la $layers, graphics.layer.1
  la $layers.which, graphics.layer.which
  sll $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  sll $x, $x, 2
  sll $aux, $which_layer, 18
  add $layers, $layers, $x
  add $layers, $layers, $aux
  lw $height, 0($image)
  lw $width,  4($image)
  move $index, $zero

loop:
  sw $zero, 0($layers)
  lbu $aux, 0($layers.which)
  bne $aux, $which_layer, loop.next
  move $aux, $which_layer
  beq $aux, $zero, loop.next
  beq $aux, 1, loop.layer2
  beq $aux, 2, loop.layer3
loop.layer4:
  lw $aux, -SCREEN_SIZE_WORDS($layers)
  andi $aux, $aux, 0xff000000
  beq $aux, $zero, loop.layer4.b
  li $aux, 2
  sb $aux, 0($layers.which)
  j loop.next
loop.layer4.b:
  lw $aux, -SCREEN_SIZE_WORDS_2x($layers)
  andi $aux, $aux, 0xff000000
  beq $aux, $zero, loop.layer4.c
  li $aux, 1
  sb $aux, 0($layers.which)
  j loop.next
loop.layer4.c:
  sb $zero, 0($layers.which)
  j loop.next
  
loop.layer3:
  lw $aux, -SCREEN_SIZE_WORDS($layers)
  andi $aux, $aux, 0xff000000
  beq $aux, $zero, loop.layer3.b
  li $aux, 1
  sb $aux, 0($layers.which)
  j loop.next
loop.layer3.b:
  sb $zero, 0($layers.which)
  j loop.next
  
loop.layer2:
  sb $zero, 0($layers.which)
  
loop.next:
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  bne $index, $w, loop
  sll $aux, $width, 2
  sub $layers, $layers, $aux
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $layers.which, $layers.which, 256
  move $index, $zero
  addi $h, $h, -1
  bne $h, $zero, loop
end:
.end_macro


.macro graphics.show.impl($graphics, $layers, $layers.which, $color, $index, $aux)
  la $graphics, static_data
  la $layers, graphics.layer.1 
  la $layers.which, graphics.layer.which
  li $index, SCREEN_SIZE_BYTES
loop:
  lbu $aux, 0($layers.which)
  sll $aux, $aux, 18
  add $aux, $layers, $aux
  lw $color, 0($aux)
  sw $color, 0($graphics)
  addi $graphics, $graphics, 4
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, -1
  bne $index, $zero, loop
.end_macro

.macro graphics.show_area.impl($x, $y, $height, $width, $graphics, $layers, $layers.which, $color, $index, $aux)
  la $graphics, static_data
  la $layers, graphics.layer.1 
  la $layers.which, graphics.layer.which
  sll $y, $y, 8
  add $x, $x, $y
  add $layers.which, $layers.which, $x
  sll $x, $x, 2
  add $layers, $layers, $x
  add $graphics, $graphics, $x
  move $index, $zero
loop:
  lbu $aux, 0($layers.which)
  sll $aux, $aux, 18
  add $aux, $layers, $aux
  lw $color, 0($aux)
  sw $color, 0($graphics)
  addi $graphics, $graphics, 4
  addi $layers, $layers, 4
  addi $layers.which, $layers.which, 1
  addi $index, $index, 1
  bne $index, $width, loop
  sll $aux, $width, 2
  sub $layers, $layers, $aux
  sub $graphics, $graphics, $aux
  sub $layers.which, $layers.which, $width
  addi $layers, $layers, 1024
  addi $graphics, $graphics, 1024
  addi $layers.which, $layers.which, 256
  move $index, $zero
  addi $height, $height, -1
  bne $height, $zero, loop
.end_macro

graphics.clear_image:
  graphics.clear_image.impl($a0, $a1, $a2, $a3, $t0, $t1, $t2, $t3, $t4, $t5)
  jr $ra

graphics.clear_image_partial:
  graphics.clear_image_partial.impl($a0, $a1, $a2, $a3, $v0, $v1, $t0, $t1, $t2, $t3, $t4, $t5)
  jr $ra

graphics.mario.load_image:
  sw $a0, mario.last_sprite
  lw $t0, mario.invulnerability
  andi $t0, $t0, 1
  beq $t0, $zero, graphics.load_image
  jr $ra

graphics.load_image:
  graphics.load_image.impl($a0, $a1, $a2, $a3, $t0, $t1, $t2, $t3, $t4, $t5, $t6)
  jr $ra

graphics.load_image_downup:
  graphics.load_image_downup.impl($a0, $a1, $a2, $a3, $t0, $t1, $t2, $t3, $t4, $t5, $t6)
  jr $ra

graphics.load_image_partial:
  graphics.load_image_partial.impl($a0, $a1, $a2, $a3, $v0, $v1, $t0, $t1, $t2, $t3, $t4, $t5, $t6)
  jr $ra

graphics.show:
  graphics.show.impl($t0, $t1, $t2, $t3, $t4, $t5)
  jr $ra

graphics.show_area:
  graphics.show_area.impl($a0, $a1, $a2, $a3, $t0, $t1, $t2, $t3, $t4, $t5)
  jr $ra


#endif
