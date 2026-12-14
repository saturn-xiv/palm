import palm_svg from "./assets/Palm.svg";
import { password_box } from "./plugins/portal";

const Widget = () => {
  return (
    <div>
      Router{password_box("hello,palm!")}
      <img src={palm_svg} />
    </div>
  );
};

export default Widget;
