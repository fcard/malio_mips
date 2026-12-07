.data
coins: .word 0
coins_prev: .word -1
number_sprites:
  .word sprite.bin.Sprites.Font.0
  .word sprite.bin.Sprites.Font.1
  .word sprite.bin.Sprites.Font.2
  .word sprite.bin.Sprites.Font.3
  .word sprite.bin.Sprites.Font.4
  .word sprite.bin.Sprites.Font.5
  .word sprite.bin.Sprites.Font.6
  .word sprite.bin.Sprites.Font.7
  .word sprite.bin.Sprites.Font.8
  .word sprite.bin.Sprites.Font.9

.text
coin_ui.interaction:
  addi $sp, $sp, -20
  sw $ra, 0($sp)
  sw $s0, 4($sp)
  sw $s1, 8($sp)
  sw $s2, 12($sp)
  sw $s3, 16($sp)

  move $s0, $a0
  move $s1, $a1
  move $s2, $v0

  lw $t0, coins
  lw $t1, coins_prev

  li $s3, 8
  beq $t0, $t1, coin_ui.interaction.continue
  addi $sp, $sp, -4
  sw $s4, 0($sp)
  
  sw $t0, coins_prev

  li $t1, 10
  div $t0, $t1
  mflo $t0
  mfhi $t1
  sll $t0, $t0, 2
  sll $t1, $t1, 2

  la $t2, number_sprites
  add $s3, $t0, $t2
  add $s4, $t1, $t2
  lw $s3, 0($s3)
  lw $s4, 0($s4)

  move $a0, $s3
  li $a1, 3
  addi $a2, $s0, 24
  move $a3, $s1
  jal graphics.clear_image

  move $a0, $s3
  li $a1, 3
  addi $a2, $s0, 24
  move $a3, $s1
  jal graphics.load_image

  move $a0, $s4
  li $a1, 3
  addi $a2, $s0, 32
  move $a3, $s1
  jal graphics.clear_image

  move $a0, $s4
  li $a1, 3
  addi $a2, $s0, 32
  move $a3, $s1
  jal graphics.load_image
  
  li $s3, 40
  lw $s4, 0($sp)
  addi $sp, $sp, 4

coin_ui.interaction.continue:
  lw $t0, frame_count
  li $t1, 48
  div $t0, $t1
  mfhi $t0

  blt $t0, 12, coin_ui.interaction.frame1
  blt $t0, 24, coin_ui.interaction.frame2
  blt $t0, 36, coin_ui.interaction.frame3
  la $a0, sprite.bin.Sprites.Font._coin2
  j coin_ui.interaction.show

coin_ui.interaction.frame1:
  la $a0, sprite.bin.Sprites.Font._coin1
  j coin_ui.interaction.show

coin_ui.interaction.frame2:
  la $a0, sprite.bin.Sprites.Font._coin2
  j coin_ui.interaction.show

coin_ui.interaction.frame3:
  la $a0, sprite.bin.Sprites.Font._coin3

coin_ui.interaction.show:
  li $a1, 3
  move $a2, $s0
  move $a3, $s1
  jal graphics.load_image

  la $a0, sprite.bin.Sprites.Font._cross
  li $a1, 3
  addi $a2, $s0, 12
  move $a3, $s1
  jal graphics.load_image

  move $a0, $s0
  move $a1, $s1
  li $a2, 8
  move $a3, $s3
  jal graphics.show_area

coin_ui.interaction.return:
  lw $ra, 0($sp)
  lw $s0, 4($sp)
  lw $s1, 8($sp)
  lw $s2, 12($sp)
  lw $s3, 16($sp)
  addi $sp, $sp, 20
  jr $ra


