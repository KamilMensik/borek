# frozen_string_literal: true

class Bullet < Borek::Scriptable
  include Area

  def on_create
    @ttl = 6
    @active = true
  end

  def on_update(delta)
    return destroy if (@ttl -= delta) <= 0

    position.x += speed_x * delta
    position.y += speed_y * delta
  end

  def on_body_entered(args)
    return unless @active

    other = args[:other]

    if tags.include? :bullet_player
      return unless other.tags.include? :enemy

      play_sound('assets/sounds/enemy_hit.snd')
      other.health -= 1
      destroy
    end

    if tags.include? :bullet_enemy
      return unless other.tags.include? :player

      play_sound('assets/sounds/player_hit.snd')
      other.health -= 1
      destroy
    end
  end

  def play_sound(path)
    sp = SoundPlayer.new
    sp.destroy_on_finish = true
    sp.asset = asset(path)
    sp.play
  end
end
