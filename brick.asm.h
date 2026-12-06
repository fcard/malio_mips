.data
brick_fragments:
  .word sprite.bin.Sprites.brick_fragment1
  .word sprite.bin.Sprites.brick_fragment2
  .word sprite.bin.Sprites.brick_fragment3
  .word sprite.bin.Sprites.brick_fragment4
 
.text
brick.interaction:
  addi $sp, $sp, -20
  sw $ra, 0($sp)
  sw $s0, 4($sp)
  sw $s1, 8($sp)
  sw $s2, 12($sp)
  sw $s3, 16($sp)

  move $s0, $a0
  move $s1, $a1
  move $s2, $a2
  move $s3, $v0
  
  beq $s2, 15, brick.interaction.finish
  andi $t0, $s2, 1
  beq $t0, $zero, brick.interaction.next

  la $a0, sprite.bin.Sprites.brick
  li $a1, 1
  move $a2, $s0
  move $a3, $s1
  jal graphics.clear_image

  blt $s2, 7, brick.interaction.move_up
  bge $s2, 9, brick.interaction.move_down
  j brick.interaction.show

brick.interaction.move_down:
  addi $s1, $s1, 1
  j brick.interaction.show
  
brick.interaction.move_up:
  addi $s1, $s1, -1

brick.interaction.show:
  la $a0, sprite.bin.Sprites.brick
  li $a1, 1
  move $a2, $s0
  move $a3, $s1
  jal graphics.load_image

  move $a0, $s0
  addi $a1, $s1, -1
  li $a2, 18
  li $a3, 16
  jal graphics.show_area

  sw $s1, 8($s3)
  j brick.interaction.next
  
brick.interaction.finish:
  move $a0, $s3
  jal interactions.remove
  j brick.interaction.return

brick.interaction.next:
  addi $s2, $s2, 1
  sw $s2, 12($s3)

brick.interaction.return:
  lw $ra, 0($sp)
  lw $s0, 4($sp)
  lw $s1, 8($sp)
  lw $s2, 12($sp)
  lw $s3, 16($sp)
  addi $sp, $sp, 20
  jr $ra

brick.interaction.break:
  addi $sp, $sp, -20
  sw $ra, 0($sp)
  sw $s0, 4($sp)
  sw $s1, 8($sp)
  sw $s2, 12($sp)
  sw $s3, 16($sp)

  move $s0, $a0
  move $s1, $a1
  move $s2, $a2
  move $s3, $v0
  
  la $a0, sprite.bin.Sprites.brick
  li $a1, 1
  move $a2, $s0
  move $a3, $s1
  jal graphics.clear_image

  move $a0, $s0
  move $a1, $s1
  li $a2, 16
  li $a3, 16
  jal graphics.show_area

  move $a0, $s3
  jal interactions.remove

  la $v0, brick.interaction.fragment
  addi $a0, $s0, 4
  addi $a1, $s1, -4
  li $a2, -24
  li $a3, 1
  jal interactions.add

  la $v0, brick.interaction.fragment
  addi $a0, $s0, -4
  addi $a1, $s1, -4
  li $a2, -24
  li $a3, -1
  jal interactions.add

  la $v0, brick.interaction.fragment
  addi $a0, $s0, 4
  addi $a1, $s1, 4
  li $a2, 0
  li $a3, 1
  jal interactions.add

  la $v0, brick.interaction.fragment
  addi $a0, $s0, -4
  addi $a1, $s1, 4
  li $a2, 0
  li $a3, -1
  jal interactions.add

  lw $ra, 0($sp)
  lw $s0, 4($sp)
  lw $s1, 8($sp)
  lw $s2, 12($sp)
  lw $s3, 16($sp)
  addi $sp, $sp, 20
  jr $ra

brick.interaction.fragment:
  addi $sp, $sp, -24
  sw $ra, 0($sp)
  sw $s0, 4($sp)
  sw $s1, 8($sp)
  sw $s2, 12($sp)
  sw $s3, 16($sp)
  sw $s4, 20($sp)

  move $s0, $a0
  move $s1, $a1
  move $s2, $a2
  move $s3, $a3
  move $s4, $v0

  la $a0, sprite.bin.Sprites.brick_fragment1
  li $a1, 3
  move $a2, $s0
  move $a3, $s1
  jal graphics.clear_image

  add $s0, $s0, $s3
  blt $s0, $zero, brick.interaction.fragment.finish
  bge $s0, 248, brick.interaction.fragment.finish

  sra $t0, $s2, 3
  add $s1, $s1, $t0
  blt $s1, $zero, brick.interaction.fragment.finish
  bge $s1, 248, brick.interaction.fragment.finish

bge $s2, 24, brick.interaction.fragment.no_speed_change
  addi $s2, $s2, 1

brick.interaction.fragment.no_speed_change:
  sw $s0, 4($s4)
  sw $s1, 8($s4)
  sw $s2, 12($s4)

  la $t0, brick_fragments
  lw $t1, frame_count
  sra $t1, $t1, 2
  andi $t1, $t1, 3
  sll $t1, $t1, 2
  add $t0, $t0, $t1
  lw $a0, 0($t0)
  li $a1, 3
  move $a2, $s0
  move $a3, $s1
  jal graphics.load_image

  addi $a0, $s0, -1
  move $a1, $s1
bge $zero, $s2, brick.interaction.fragment.neg_speed_y
  addi $a1, $s1, -3
brick.interaction.fragment.neg_speed_y:
  li $a2, 11
  li $a3, 10
  jal graphics.show_area

  j brick.interaction.fragment.return

brick.interaction.fragment.finish:
  lw $a0, 4($s4)
  lw $a1, 8($s4)
  li $a2, 8
  li $a3, 8
  jal graphics.show_area

  move $a0, $s4
  jal interactions.remove
  
brick.interaction.fragment.return:
  lw $ra, 0($sp)
  lw $s0, 4($sp)
  lw $s1, 8($sp)
  lw $s2, 12($sp)
  lw $s3, 16($sp)
  lw $s4, 20($sp)
  addi $sp, $sp, 24
  jr $ra

