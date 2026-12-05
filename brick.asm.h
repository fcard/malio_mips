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

