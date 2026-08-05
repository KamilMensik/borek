# frozen_string_literal: true

class Player < Borek::Scriptable
  MOVEMENT_SPEED = 240

  include DynamicBody

  def on_create
    @alive = true

    @high_score = 0
    return unless BFile.exists? 'user_data.yaml'

    file = BFile.open('user_data.yaml')
    data = YAML.parse(file).to_rb
    file.close

    @high_score = data['high_score']
  end

  def on_update(delta)
    unless @alive
      if @wait <= 0
        if score > @high_score
          file = BFile.open('user_data.yaml', 'w')
          file << { high_score: score }.to_yaml
          file.close
        end

        Borek::Scene.restart
      end

      return @wait -= delta
    end

    if health <= 0
      @alive = false
      @wait = 1.5
      sp = SoundPlayer.new
      sp.destroy_on_finish = true
      sp.asset = asset('assets/sounds/player_death.snd')
      sp.play
    end

    input = Borek::Input.axis
    speed = input == Vec2[0, 0] ? Vec2[0, 0] : input * MOVEMENT_SPEED

    move_and_collide(speed * delta)

    root.find_child('ScoreText').text = "Score: #{score}\nHighScore: #{@high_score}"

    if Borek::Input.key_just_pressed?(:space)
      bullet = asset('bullet_player.scn').create

      bullet.parent = root.find_child('Bullets')
      bullet.position = position + Vec2[14, 24]
      bullet.speed_x = 0
      bullet.speed_y = 120
    end
  end
end
